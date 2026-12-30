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

constexpr auto MUTANT_MOTION = Motion{ 3, 0.2 };
constexpr auto TRAIT_PROBABILITY = 0.5;
constexpr auto INCREASE_FACTOR = 1.15;
constexpr auto DECREASE_FACTOR = 0.85;
constexpr auto MIN_PHOTOSYNTHESIS_RATE = 0.5;
constexpr auto MAX_PHOTOSYNTHESIS_RATE = 5.;
constexpr auto MIN_MOVEMENT_SPEED = 1.;
constexpr auto MAX_MOVEMENT_SPEED = 30.;
constexpr auto MAX_FOOD_RADIUS = 50.;
constexpr auto CROWDING_START = 80;
constexpr auto CROWDING_RANGE = 100.;
constexpr auto MIN_PLANT_SPACING = 8.;
constexpr auto EXTRA_PLANT_SPACING = 6.;
constexpr auto MAX_PLACEMENT_ATTEMPTS = 12;

static void Mutate(Registry& registry, const Entity child, std::mt19937& random)
{
	registry.AddComponent(child, Mutated{});
	auto* photo = registry.FindComponent<Photosynthesis>(child);
	if (photo && !registry.HasComponent<Motion>(child))
	{
		registry.AddComponent(child, MUTANT_MOTION);
	}

	const double factor = std::bernoulli_distribution(TRAIT_PROBABILITY)(random) ? INCREASE_FACTOR : DECREASE_FACTOR;
	if (photo)
	{
		photo->rate = std::clamp(photo->rate * factor, MIN_PHOTOSYNTHESIS_RATE, MAX_PHOTOSYNTHESIS_RATE);
	}
	if (auto* motion = registry.FindComponent<Motion>(child))
	{
		motion->speed = std::clamp(motion->speed * factor, MIN_MOVEMENT_SPEED, MAX_MOVEMENT_SPEED);
	}
	if (auto* diet = registry.FindComponent<Diet>(child))
	{
		diet->radius = std::clamp(diet->radius * factor, diet->radiusEat, std::max(diet->radiusEat, MAX_FOOD_RADIUS));
	}

	if (std::bernoulli_distribution(TRAIT_PROBABILITY)(random))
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
	const double energy)
{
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
	const double density = std::clamp((plantCount - CROWDING_START) / CROWDING_RANGE, 0., 1.);
	return MIN_PLANT_SPACING + EXTRA_PLANT_SPACING * density;
}

static bool CanPlacePlant(
	const Registry& registry,
	const Grid& plants,
	const Position point,
	const Entity ignored,
	const std::vector<Position>& reserved,
	const double spacing)
{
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

static std::vector<Entity> CollectReadyParents(Registry& registry)
{
	std::vector<Entity> parents;
	registry.Each<Reproduction, Energy, const Position>([&](const Entity entity, Reproduction& reproduction, const Energy& energy, const Position&) {
		reproduction.elapsed += DT;
		if (reproduction.elapsed + TIME_TOLERANCE >= reproduction.interval && energy.current > reproduction.threshold && !registry.HasComponent<Poisoning>(entity))
		{
			parents.push_back(entity);
		}
	});
	return parents;
}

static int CountPlants(const Registry& registry)
{
	int plantCount = 0;
	registry.Each<FoodSource>([&](Entity, const FoodSource& food) {
		if (food.kind == Food::Plant)
		{
			++plantCount;
		}
	});

	return plantCount;
}

static std::vector<Position> FindChildPositions(const Registry& registry, const Grid& grid, std::mt19937& random, Entity entity, bool plant, double spacing)
{
	const auto p = registry.GetComponent<Position>(entity);
	const auto& reproduction = registry.GetComponent<Reproduction>(entity);
	const auto radius = reproduction.radius;
	const bool division = reproduction.method == Method::Division;
	const std::size_t count = division ? 2 : 1;
	std::vector<Position> positions;

	std::uniform_real_distribution<double> x(std::max(0., p.x - radius), std::min(WIDTH, p.x + radius));
	std::uniform_real_distribution<double> y(std::max(0., p.y - radius), std::min(HEIGHT, p.y + radius));
	for (int attempt = 0; attempt < MAX_PLACEMENT_ATTEMPTS && positions.size() < count; ++attempt)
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
		positions.clear();
	}
	return positions;
}

static void Reproduce(Registry& registry, Grid& grid, std::mt19937& random, double mutationChance, Entity entity, int& plantCount)
{
	auto& reproduction = registry.GetComponent<Reproduction>(entity);
	auto& energy = registry.GetComponent<Energy>(entity);
	bool division = reproduction.method == Method::Division;
	auto food = registry.FindComponent<FoodSource>(entity);
	bool plant = food && food->kind == Food::Plant;
	auto positions = FindChildPositions(registry, grid, random, entity, plant, PlantSpacing(plantCount));
	if (positions.empty())
	{
		return;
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

void UpdateReproduction(Registry& registry, Grid& grid, std::mt19937& random, const double mutationChance)
{
	auto parents = CollectReadyParents(registry);
	if (parents.empty())
	{
		return;
	}
	int plantCount = CountPlants(registry);
	for (const auto entity : parents)
	{
		Reproduce(registry, grid, random, mutationChance, entity, plantCount);
	}
}
