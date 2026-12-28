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
#include "../Components/Velocity.h"
#include "../Direction.h"
#include "Systems.h"
#include <numbers>
#include <optional>

static bool CanEat(const Registry& registry, Food diet, Entity target)
{
	const auto* source = registry.FindComponent<FoodSource>(target);
	if (!source || source->kind != diet)
	{
		return false;
	}
	const auto* energy = registry.FindComponent<Energy>(target);
	if (!energy || energy->current <= 0)
	{
		return false;
	}
	if (diet == Food::Animal)
	{
		const auto* targetDiet = registry.FindComponent<Diet>(target);
		if (targetDiet && targetDiet->kind == Food::Animal)
		{
			return false;
		}
	}
	return true;
}

static std::optional<Entity> FindFood(const Registry& registry, const Grid& grid, Entity entity, Position center, Food diet, double radius)
{
	std::optional<Entity> result;
	grid.Visit(center, radius, [&](Entity other, Position, double distance) {
		if (other != entity && distance <= radius && CanEat(registry, diet, other))
		{
			result = other;
			radius = distance;
		}
	});
	return result;
}

static bool Escape(const Registry& registry, const Grid& grid, Entity entity, Position p, Velocity& velocity)
{
	const auto* flee = registry.FindComponent<Flee>(entity);
	if (!flee)
	{
		return false;
	}

	Position away{};
	bool danger = false;
	grid.Visit(p, flee->radius, [&](Entity other, Position threat, double) {
		const auto* diet = registry.FindComponent<Diet>(other);
		if (other != entity && diet && CanEat(registry, diet->kind, entity))
		{
			danger = true;
			away.x += p.x - threat.x;
			away.y += p.y - threat.y;
		}
	});
	if (danger)
	{
		velocity = Direction(away.x, away.y, flee->speed);
	}
	return danger;
}

static std::optional<Position> FindDistantFood(const Registry& registry, const Grid& grid, Entity entity, Position center, const Diet& diet)
{
	const double diagonal = std::hypot(WIDTH, HEIGHT);
	double radius = std::max(diet.sight, double(Grid::CELL_SIZE));
	while (radius < diagonal)
	{
		radius = std::min(diagonal, radius * 2);
		if (auto target = FindFood(registry, grid, entity, center, diet.kind, radius))
		{
			return registry.GetComponent<Position>(*target);
		}
	}
	return std::nullopt;
}

void UpdateVelocity(Registry& registry, const Grid& grid, std::mt19937& random)
{
	registry.Each<Position, Energy, Motion, Velocity>([&](Entity entity, Position p, const Energy& energy, const Motion& movement, Velocity& velocity) {
		if (Escape(registry, grid, entity, p, velocity))
		{
			return;
		}
		constexpr double HUNGER_THRESHOLD = 0.45;
		auto speed = movement.speed;
		const auto* diet = registry.FindComponent<Diet>(entity);
		if (diet && energy.current < energy.maximum)
		{
			if (auto target = FindFood(registry, grid, entity, p, diet->kind, diet->sight))
			{
				auto food = registry.GetComponent<Position>(*target);
				velocity = Distance(p, food) <= diet->reach ? Velocity{} : Direction(food.x - p.x, food.y - p.y, speed);
				return;
			}
		}
		if (velocity.secondsRemaining <= 0)
		{
			if (diet && energy.current < energy.maximum * HUNGER_THRESHOLD)
			{
				if (auto food = FindDistantFood(registry, grid, entity, p, *diet))
				{
					velocity = Direction(food->x - p.x, food->y - p.y, speed);
					velocity.secondsRemaining = 1. - DT;
					return;
				}
			}
			double angle = std::uniform_real_distribution<double>(0, 2 * std::numbers::pi)(random);
			velocity = { speed * std::cos(angle), speed * std::sin(angle), 2 };
		}
		velocity.secondsRemaining -= DT;
	});
}

struct Bite
{
	Entity source;
	Entity consumer;
};

static void ApplyFeedingEffects(Registry& registry, const std::vector<Bite>& bites, const std::vector<Entity>& consumed)
{
	for (auto [source, consumer] : bites)
	{
		auto history = registry.FindComponent<FeedingHistory>(source);
		if (!history)
		{
			history = &registry.AddComponent(source, FeedingHistory{});
		}
		history->consumers.insert(consumer);
	}
	for (auto source : consumed)
	{
		auto food = registry.GetComponent<FoodSource>(source).kind;
		for (auto consumer : registry.GetComponent<FeedingHistory>(source).consumers)
		{
			auto energy = registry.FindComponent<Energy>(consumer);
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
			else if (!registry.HasComponent<PendingPoisoning>(consumer))
			{
				registry.AddComponent(consumer, PendingPoisoning{});
			}
		}
	}
}

void UpdateFeeding(Registry& registry, const Grid& grid)
{
	std::vector<Bite> bites;
	std::vector<Entity> consumed;
	registry.Each<Position, Diet, Energy>([&](Entity entity, const Position& position, const Diet& diet, Energy& energy) {
		if (energy.current <= 0 || energy.current >= energy.maximum)
		{
			return;
		}
		if (auto target = FindFood(registry, grid, entity, position, diet.kind, diet.reach))
		{
			auto& source = registry.GetComponent<Energy>(*target);
			double amount = std::min({ source.current, energy.maximum - energy.current, diet.rate * DT });
			source.current -= amount;
			energy.current += amount;
			if (amount > 0 && (diet.kind == Food::Animal || registry.HasComponent<Mutated>(*target)))
			{
				bites.push_back({ *target, entity });
				if (source.current <= 0)
				{
					consumed.push_back(*target);
				}
			}
		}
	});
	ApplyFeedingEffects(registry, bites, consumed);
}
