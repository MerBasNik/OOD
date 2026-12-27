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
	if (registry.HasComponent<Trail>(child))
	{
		registry.GetComponent<Trail>(child) = {};
	}
	if (registry.HasComponent<Motion>(child))
	{
		registry.AddComponent(child, Velocity{});
	}
	return child;
}

static double PlantSpacing(int plantCount)
{
	// В редкой популяции сохраняем прежний шаг, в густой оставляем больше места.
	const double density = std::clamp((plantCount - 80) / 100., 0., 1.);
	return 8. + 6. * density;
}

static bool CanPlacePlant(const Grid& plants, const Registry& registry, Position point, Entity ignored, const std::vector<Position>& reserved, double spacing)
{
	for (auto other : reserved)
	{
		if (Distance(point, other) < spacing)
		{
			return false;
		}
	}
	bool free = true;
	plants.Visit(registry, point, spacing, [&](Entity other, Position, double distance) {
		if (other != ignored && distance < spacing)
		{
			free = false;
		}
	});
	return free;
}

void UpdateReproduction(Registry& registry, std::mt19937& random, double mutationChance)
{
	Grid plants;
	int plantCount = 0;
	registry.Each<Position, FoodSource>([&](Entity entity, Position position, const FoodSource& food) {
		if (food.kind == Food::Plant)
		{
			plants.Insert(entity, position);
			++plantCount;
		}
	});

	// Снимок родителей исключает повторное размножение потомков на этом шаге.
	for (auto entity : registry.Select<Position, Energy, Reproduction>())
	{
		auto& reproduction = registry.GetComponent<Reproduction>(entity);
		auto& energy = registry.GetComponent<Energy>(entity);
		reproduction.elapsed += DT;
		if (reproduction.elapsed + 1e-9 < reproduction.interval || energy.current <= reproduction.threshold || registry.HasComponent<Poisoning>(entity))
		{
			continue;
		}
		auto p = registry.GetComponent<Position>(entity);
		bool division = reproduction.method == Method::Division;
		auto food = registry.FindComponent<FoodSource>(entity);
		bool plant = food && food->kind == Food::Plant;
		std::size_t count = division ? 2 : 1;
		std::vector<Position> positions;
		// Равномерная выборка из пересечения круга с полем без прижатия точек к границе.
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
			if (plant && !CanPlacePlant(plants, registry, next, division ? entity : Entity{}, positions, PlantSpacing(plantCount)))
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
