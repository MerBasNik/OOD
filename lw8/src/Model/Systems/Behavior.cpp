//
// Created by Вадим Патрушев on 27.12.2026.
//

#include "../Components/Diet.h"
#include "../Components/Energy.h"
#include "../Components/FeedingHistory.h"
#include "../Components/Flee.h"
#include "../Components/Food.h"
#include "../Components/FoodSource.h"
#include "../Components/Motion.h"
#include "../Components/Mutated.h"
#include "../Components/PendingPoisoning.h"
#include "../Components/Poisoning.h"
#include "../Components/Position.h"
#include "../Components/Toxicity.h"
#include "../Components/Velocity.h"
#include "../Direction.h"
#include "Poison.h"
#include "Systems.h"
#include <numbers>
#include <optional>

constexpr auto FOOD_DISTANCE_OFFSET = 1;
constexpr auto MIN_THREAT_DISTANCE_SQUARED = 1e-6;
constexpr auto SEARCH_RADIUS_FACTOR = 2;
constexpr auto PURSUIT_SECONDS = 1.;
constexpr auto WANDER_SECONDS = 2;
constexpr double HUNGRY_THRESHOLD = 0.45;

struct FeedData
{
	Entity source;
	Entity consumer;
};

static const Energy* EdibleEnergy(const Registry& registry, const Food diet, const Entity target)
{
	const auto* source = registry.FindComponent<FoodSource>(target);
	if (!source || source->kind != diet)
	{
		return nullptr;
	}
	const auto* energy = registry.FindComponent<Energy>(target);
	if (!energy || energy->current <= 0)
	{
		return nullptr;
	}
	if (diet == Food::Animal)
	{
		const auto* targetDiet = registry.FindComponent<Diet>(target);
		if (targetDiet && targetDiet->kind == Food::Animal)
		{
			return nullptr;
		}
	}
	return energy;
}

static std::optional<Entity> FindFood(
	const Registry& registry,
	const Grid& grid,
	const Entity entity,
	const Position center,
	const Food diet,
	const double radius)
{
	std::optional<Entity> result;
	double best = 0;
	grid.Visit(center, radius, [&](Entity other, Position, const double distance) {
		if (auto energy = EdibleEnergy(registry, diet, other); other != entity && energy)
		{
			const double score = energy->current / (FOOD_DISTANCE_OFFSET + distance);
			if (!result || score > best || (score == best && other < *result))
			{
				result = other;
				best = score;
			}
		}
	});
	return result;
}

static bool Escape(const Registry& registry, const Grid& grid, const Entity entity, const Position p, Velocity& velocity)
{
	const auto* flee = registry.FindComponent<Flee>(entity);
	if (!flee)
	{
		return false;
	}

	Position away{};
	bool danger = false;
	grid.Visit(p, flee->radius, [&](Entity other, Position threat, double distance) {
		const auto* diet = registry.FindComponent<Diet>(other);
		if (other != entity && diet && EdibleEnergy(registry, diet->kind, entity))
		{
			danger = true;
			const double weight = 1 / std::max(MIN_THREAT_DISTANCE_SQUARED, distance * distance);
			away.x += (p.x - threat.x) * weight;
			away.y += (p.y - threat.y) * weight;
		}
	});
	if (danger)
	{
		velocity = Direction(away.x, away.y, flee->speed);
	}
	return danger;
}

static std::optional<Position> FindDistantFood(
	const Registry& registry,
	const Grid& grid,
	const Entity entity,
	const Position center,
	const Diet& diet)
{
	const double diagonal = std::hypot(WIDTH, HEIGHT);
	double radius = std::max(diet.radius, double(Grid::CELL_SIZE));
	while (radius < diagonal)
	{
		radius = std::min(diagonal, radius * SEARCH_RADIUS_FACTOR);
		if (auto target = FindFood(registry, grid, entity, center, diet.kind, radius))
		{
			return registry.GetComponent<Position>(*target);
		}
	}
	return std::nullopt;
}

void UpdateVelocity(Registry& registry, const Grid& grid, std::mt19937& random)
{
	registry.Each<const Position, Energy, Motion, Velocity>([&](
		const Entity entity,
		const Position p,
		const Energy& energy,
		const Motion& movement,
		Velocity& velocity
	) {
		if (Escape(registry, grid, entity, p, velocity))
		{
			return;
		}
		auto speed = movement.speed;
		const auto* diet = registry.FindComponent<Diet>(entity);
		if (diet && energy.current < energy.maximum)
		{
			if (const auto target = FindFood(registry, grid, entity, p, diet->kind, diet->radius))
			{
				const auto food = std::as_const(registry).GetComponent<Position>(*target);
				velocity = Distance(p, food) <= diet->radiusEat ? Velocity{} : Direction(food.x - p.x, food.y - p.y, speed);
				return;
			}
		}
		if (velocity.secondsRemaining <= 0)
		{
			if (diet && energy.current < energy.maximum * HUNGRY_THRESHOLD)
			{
				if (auto food = FindDistantFood(registry, grid, entity, p, *diet))
				{
					velocity = Direction(food->x - p.x, food->y - p.y, speed);
					velocity.secondsRemaining = PURSUIT_SECONDS - DT;
					return;
				}
			}
			const double angle = std::uniform_real_distribution<double>(0, 2 * std::numbers::pi)(random);
			velocity = { speed * std::cos(angle), speed * std::sin(angle), WANDER_SECONDS };
		}
		velocity.secondsRemaining -= DT;
	});
}

static void RecordFeedingHistory(Registry& registry, const std::vector<FeedData>& feedData)
{
	for (auto [source, consumer] : feedData)
	{
		auto history = registry.FindComponent<FeedingHistory>(source);
		if (!history)
		{
			history = &registry.AddComponent(source, FeedingHistory{});
		}
		history->consumers.insert(consumer);
	}
}

static void ApplyFeedingEffects(Registry& registry, const std::vector<Entity>& consumed)
{
	for (const auto source : consumed)
	{
		const auto food = registry.GetComponent<FoodSource>(source).kind;
		for (const auto consumer : registry.GetComponent<FeedingHistory>(source).consumers)
		{
			const auto energy = registry.FindComponent<Energy>(consumer);
			if (!energy || energy->current <= 0)
			{
				continue;
			}
			if (food == Food::Plant)
			{
				registry.AddComponent(consumer, Mutated{});
			}
			else if (!registry.HasComponent<Mutated>(source))
			{
				registry.RemoveComponent<Poisoning>(consumer);
				registry.RemoveComponent<PendingPoisoning>(consumer);
			}
			else if (!registry.HasComponent<PendingPoisoning>(consumer) && PoisonVulnerability(registry, consumer) > 0)
			{
				registry.AddComponent(consumer, PendingPoisoning{});
			}
		}
	}
}

void UpdateFeeding(Registry& registry, const Grid& grid)
{
	std::vector<FeedData> feedData;
	std::vector<Entity> consumed;
	registry.Each<const Position, Diet, Energy>([&](Entity entity, const Position& position, const Diet& diet, Energy& energy) {
		if (energy.current <= 0 || energy.current >= energy.maximum)
		{
			return;
		}
		if (auto target = FindFood(registry, grid, entity, position, diet.kind, diet.radiusEat))
		{
			auto& source = registry.GetComponent<Energy>(*target);
			double amount = std::min({ source.current, energy.maximum - energy.current, diet.rate * DT });
			source.current -= amount;
			const auto* toxin = registry.FindComponent<Toxicity>(*target);
			const double dose = toxin ? std::clamp(toxin->strength, 0., 1.) * PoisonVulnerability(registry, entity) : 0;
			energy.current = std::max(0., energy.current + amount * (1 - 2 * dose));
			if (amount > 0 && (diet.kind == Food::Animal || registry.HasComponent<Mutated>(*target)))
			{
				feedData.push_back({ *target, entity });
				if (source.current <= 0)
				{
					consumed.push_back(*target);
				}
			}
		}
	});
	RecordFeedingHistory(registry, feedData);
	ApplyFeedingEffects(registry, consumed);
}
