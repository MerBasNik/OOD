//
// Created by Вадим Патрушев on 27.12.2026.
//

#include "../Components/Reproduction.h"
#include "../Components/Energy.h"
#include "../Components/FeedingHistory.h"
#include "../Components/Food.h"
#include "../Components/FoodSource.h"
#include "../Components/Method.h"
#include "../Components/Motion.h"
#include "../Components/Mutated.h"
#include "../Components/PendingPoisoning.h"
#include "../Components/Photosynthesis.h"
#include "../Components/Poisoning.h"
#include "../Components/Position.h"
#include "../Components/Trail.h"
#include "../Components/Velocity.h"
#include "Systems.h"

static Entity CreateChild(Registry& registry, std::mt19937& random, double mutationChance, Entity parent, Position p, double energy)
{
	auto child = registry.CloneEntity(parent);
	registry.RemoveComponent<PendingPoisoning>(child);
	registry.RemoveComponent<FeedingHistory>(child);
	registry.GetComponent<Position>(child) = p;
	registry.GetComponent<Energy>(child).current = energy;
	registry.GetComponent<Reproduction>(child).elapsed = 0;
	if (!registry.HasComponent<Motion>(child) && registry.HasComponent<Photosynthesis>(child) && std::uniform_real_distribution<double>(0, 1)(random) < mutationChance)
	{
		registry.AddComponent(child, Mutated{});
		registry.AddComponent(child, Motion{ 3, 0.2 });
	}
	if (auto* trail = registry.FindComponent<Trail>(child))
	{
		*trail = {};
	}
	if (registry.HasComponent<Motion>(child))
	{
		registry.AddComponent(child, Velocity{});
	}
	return child;
}

static double PlantSpacing(int plantCount)
{
	const double density = std::clamp((plantCount - 80) / 100., 0., 1.);
	return 8. + 6. * density;
}

static bool CanPlacePlant(const Grid& plants, Position point, Entity ignored, const std::vector<Position>& reserved, double spacing)
{
	for (auto other : reserved)
	{
		if (Distance(point, other) < spacing)
		{
			return false;
		}
	}
	bool free = true;
	plants.Visit(point, spacing, [&](Entity other, Position, double distance) {
		if (other != ignored && distance < spacing)
		{
			free = false;
		}
	});
	return free;
}

void UpdateReproduction(Registry& registry, std::mt19937& random, double mutationChance)
{
	std::vector<Entity> parents;
	registry.Each<Reproduction, Energy, Position>([&](Entity entity, Reproduction& reproduction, const Energy& energy, const Position&) {
		reproduction.elapsed += DT;
		if (reproduction.elapsed + 1e-9 >= reproduction.interval && energy.current > reproduction.threshold && !registry.HasComponent<Poisoning>(entity))
		{
			parents.push_back(entity);
		}
	});
	if (parents.empty())
	{
		return;
	}
	Grid plants;
	int plantCount = 0;
	registry.Each<Position, FoodSource>([&](Entity entity, Position position, const FoodSource& food) {
		if (food.kind == Food::Plant)
		{
			plants.Insert(entity, position);
			++plantCount;
		}
	});

	for (auto entity : parents)
	{
		auto& reproduction = registry.GetComponent<Reproduction>(entity);
		auto& energy = registry.GetComponent<Energy>(entity);
		auto p = registry.GetComponent<Position>(entity);
		bool division = reproduction.method == Method::Division;
		auto food = registry.FindComponent<FoodSource>(entity);
		bool plant = food && food->kind == Food::Plant;
		std::size_t count = division ? 2 : 1;
		std::vector<Position> positions;
		const double spacing = PlantSpacing(plantCount);
		const double radius = reproduction.radius;
		std::uniform_real_distribution<double> x(std::max(0., p.x - radius), std::min(WIDTH, p.x + radius));
		std::uniform_real_distribution<double> y(std::max(0., p.y - radius), std::min(HEIGHT, p.y + radius));
		for (int attempt = 0; attempt < 12 && positions.size() < count; ++attempt)
		{
			Position next{ x(random), y(random) };
			if (Distance(p, next) > radius)
			{
				continue;
			}
			if (plant && !CanPlacePlant(plants, next, division ? entity : Entity{}, positions, spacing))
			{
				continue;
			}
			positions.push_back(next);
		}
		if (positions.size() != count)
		{
			continue;
		}
		if (plant)
		{
			++plantCount;
		}
		energy.current /= 2;
		reproduction.elapsed = 0;
		for (auto next : positions)
		{
			auto child = CreateChild(registry, random, mutationChance, entity, next, energy.current);
			if (plant)
			{
				plants.Insert(child, next);
			}
		}
		if (division)
		{
			if (plant)
			{
				plants.Remove(entity, p);
			}
			registry.DestroyEntity(entity);
		}
	}
}
