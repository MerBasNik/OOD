//
// Created by Вадим Патрушев on 27.12.2026.
//

#include "../Components/Reproduction.h"
#include "../Components/Diet.h"
#include "../Components/Energy.h"
#include "../Components/FeedingHistory.h"
#include "../Components/Food.h"
#include "../Components/FoodSource.h"
#include "../Components/Method.h"
#include "../Components/Motion.h"
#include "../Components/Mutated.h"
#include "../Components/PendingPoisoning.h"
#include "../Components/Photosynthesis.h"
#include "../Components/PoisonResistance.h"
#include "../Components/Poisoning.h"
#include "../Components/Position.h"
#include "../Components/Toxicity.h"
#include "../Components/Trail.h"
#include "../Components/Velocity.h"
#include "Systems.h"

static void Mutate(Registry& registry, const Entity child, std::mt19937& random)
{
	registry.AddComponent(child, Mutated{});
	auto* photo = registry.FindComponent<Photosynthesis>(child);
	if (photo && !registry.HasComponent<Motion>(child))
	{
		registry.AddComponent(child, Motion{ 3, 0.2 });
	}

	const double factor = std::bernoulli_distribution(0.5)(random) ? 1.15 : 0.85;
	if (photo)
	{
		photo->rate = std::clamp(photo->rate * factor, 0.5, 5.);
	}
	if (auto* motion = registry.FindComponent<Motion>(child))
	{
		motion->speed = std::clamp(motion->speed * factor, 1., 30.);
	}
	if (auto* diet = registry.FindComponent<Diet>(child))
	{
		diet->radius = std::clamp(diet->radius * factor, diet->radiusEat, std::max(diet->radiusEat, 50.));
	}

	if (std::bernoulli_distribution(0.5)(random))
	{
		registry.AddComponent(child, Toxicity{});
	}
	else
	{
		registry.AddComponent(child, PoisonResistance{});
	}
}

static void CreateChild(
	Registry& registry,
	std::mt19937& random,
	const double mutationChance,
	const Entity parent,
	const Position p,
	const double energy
) {
	const auto child = registry.CloneEntity(parent);
	registry.RemoveComponent<PendingPoisoning>(child);
	registry.RemoveComponent<FeedingHistory>(child);
	registry.GetComponent<Position>(child) = p;
	registry.GetComponent<Energy>(child).current = energy;
	registry.GetComponent<Reproduction>(child).elapsed = 0;
	if (std::uniform_real_distribution<double>(0, 1)(random) < mutationChance)
	{
		Mutate(registry, child, random);
	}
	if (auto* trail = registry.FindComponent<Trail>(child))
	{
		*trail = {};
	}
	if (registry.HasComponent<Motion>(child))
	{
		registry.AddComponent(child, Velocity{});
	}
}

static double PlantSpacing(const int plantCount)
{
	const double density = std::clamp((plantCount - 80) / 100., 0., 1.);
	return 8. + 6. * density;
}

static bool CanPlacePlant(
	const Registry& registry,
	const Grid& plants,
	const Position point,
	const Entity ignored,
	const std::vector<Position>& reserved,
	const double spacing
) {
	for (const auto other : reserved)
	{
		if (Distance(point, other) < spacing)
		{
			return false;
		}
	}
	bool free = true;
	plants.Visit(point, spacing, [&](const Entity other, Position, const double distance) {
		const auto food = registry.FindComponent<FoodSource>(other);
		if (food && food->kind == Food::Plant && other != ignored && distance < spacing)
		{
			free = false;
		}
	});
	return free;
}

void UpdateReproduction(Registry& registry, Grid& grid, std::mt19937& random, const double mutationChance)
{
	std::vector<Entity> parents;
	registry.Each<Reproduction, Energy, const Position>([&](Entity entity, Reproduction& reproduction, const Energy& energy, const Position&) {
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
	int plantCount = 0;
	registry.Each<FoodSource>([&](Entity, const FoodSource& food) {
		if (food.kind == Food::Plant)
		{
			++plantCount;
		}
	});

	for (const auto entity : parents)
	{
		auto& reproduction = registry.GetComponent<Reproduction>(entity);
		auto& energy = registry.GetComponent<Energy>(entity);
		auto p = std::as_const(registry).GetComponent<Position>(entity);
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
			if (plant && !CanPlacePlant(registry, grid, next, division ? entity : Entity{}, positions, spacing))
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
		for (const auto next : positions)
		{
			CreateChild(registry, random, mutationChance, entity, next, energy.current);
		}
		if (division)
		{
			registry.DestroyEntity(entity);
		}
		grid.Update(registry);
	}
}
