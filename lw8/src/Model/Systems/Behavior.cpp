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
#include "../Components/Orientation.h"
#include "../Components/PendingPoisoning.h"
#include "../Components/Poisoning.h"
#include "../Components/Position.h"
#include "../Components/Trail.h"
#include "../Components/Velocity.h"
#include "../Direction.h"
#include "Systems.h"
#include <numbers>
#include <optional>

static bool CanEat(const Registry& registry, Entity eater, Entity target)
{
	if (eater == target || !registry.HasComponent<Diet>(eater) || !registry.HasComponent<FoodSource>(target)
		|| !registry.HasComponent<Energy>(target) || registry.GetComponent<Energy>(target).current <= 0)
	{
		return false;
	}
	auto food = registry.GetComponent<Diet>(eater).kind;
	return food == registry.GetComponent<FoodSource>(target).kind
		&& (food != Food::Animal || !registry.HasComponent<Diet>(target) || registry.GetComponent<Diet>(target).kind != Food::Animal);
}

static std::optional<Entity> FindFood(const Registry& registry, const Grid& grid, Entity entity, double radius)
{
	std::optional<Entity> result;
	auto center = registry.GetComponent<Position>(entity);
	grid.Visit(registry, center, radius, [&](Entity other, Position, double distance) {
		if (distance <= radius && CanEat(registry, entity, other))
		{
			result = other;
			radius = distance;
		}
	});
	return result;
}

static bool Escape(const Registry& registry, const Grid& grid, Entity entity, Position p, Velocity& velocity)
{
	if (!registry.HasComponent<Flee>(entity))
	{
		return false;
	}
	auto flee = registry.GetComponent<Flee>(entity);
	Position away{};
	bool danger = false;
	grid.Visit(registry, p, flee.radius, [&](Entity other, Position threat, double) {
		if (CanEat(registry, other, entity))
		{
			danger = true;
			away.x += p.x - threat.x;
			away.y += p.y - threat.y;
		}
	});
	if (danger)
	{
		velocity = Direction(away.x, away.y, flee.speed);
	}
	return danger;
}

static std::optional<Position> FindDistantFood(const Registry& registry, const Grid& grid, Entity entity, double sight)
{
	// Расширяем поиск только при выборе нового направления.
	const double diagonal = std::hypot(WIDTH, HEIGHT);
	double radius = std::max(sight, double(Grid::CELL_SIZE));
	while (radius < diagonal)
	{
		radius = std::min(diagonal, radius * 2);
		if (auto target = FindFood(registry, grid, entity, radius))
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
			if (auto target = FindFood(registry, grid, entity, diet->sight))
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
				if (auto food = FindDistantFood(registry, grid, entity, diet->sight))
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

static void UpdateTrail(Trail& trail, Position start, Position end, double distance)
{
	for (auto& print : trail.prints)
	{
		print.remaining = std::max(0., print.remaining - DT);
	}
	constexpr double stride = 2.5;
	trail.distance += distance;
	if (trail.distance < stride)
	{
		return;
	}
	trail.distance = std::fmod(trail.distance, stride);
	double angle = std::atan2(end.y - start.y, end.x - start.x);
	double side = trail.next % 2 == 0 ? 0.65 : -0.65;
	Position point{ end.x - side * std::sin(angle), end.y + side * std::cos(angle) };
	trail.prints[trail.next] = { Clamp(point), angle, Trail::lifetime };
	trail.next = (trail.next + 1) % trail.prints.size();
}

void UpdateMovement(Registry& registry)
{
	registry.Each<Position, Energy, Motion, Velocity>([&](Entity entity, Position& p, Energy& energy, const Motion& movement, const Velocity& v) {
		auto next = Clamp({ p.x + v.x * DT, p.y + v.y * DT });
		double distance = Distance(p, next);
		if (auto orientation = registry.FindComponent<Orientation>(entity); orientation && next.x != p.x)
		{
			orientation->facingLeft = next.x < p.x;
		}
		if (auto trail = registry.FindComponent<Trail>(entity))
		{
			UpdateTrail(*trail, p, next, distance);
		}
		energy.current = std::max(0., energy.current - distance * movement.cost);
		p = next;
	});
}

void UpdateFeeding(Registry& registry, const Grid& grid)
{
	std::vector<std::pair<Entity, Entity>> bites;
	std::vector<Entity> consumed;
	registry.Each<Position, Diet, Energy>([&](Entity entity, const Position&, const Diet& diet, Energy& energy) {
		if (energy.current <= 0 || energy.current >= energy.maximum)
		{
			return;
		}
		if (auto target = FindFood(registry, grid, entity, diet.reach))
		{
			auto& source = registry.GetComponent<Energy>(*target);
			double amount = std::min({ source.current, energy.maximum - energy.current, diet.rate * DT });
			source.current -= amount;
			energy.current += amount;
			if (amount > 0 && (diet.kind == Food::Animal || registry.HasComponent<Mutated>(*target)))
			{
				bites.emplace_back(*target, entity);
				if (source.current <= 0)
				{
					consumed.push_back(*target);
				}
			}
		}
	});
	// Записываем все укусы шага до обработки последней порции.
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
