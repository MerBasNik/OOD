#include "Direction.h"
#include "World.h"
#include <numbers>

bool World::CanEat(Entity eater, Entity target) const
{
	const auto& organisms = m_organisms;
	if (eater == target || !organisms.Has<Diet>(eater) || !organisms.Has<FoodSource>(target)
		|| !organisms.Has<Energy>(target) || organisms.Get<Energy>(target).current <= 0)
	{
		return false;
	}
	auto food = organisms.Get<Diet>(eater).kind;
	return food == organisms.Get<FoodSource>(target).kind
		&& (food != Food::Animal || !organisms.Has<Diet>(target) || organisms.Get<Diet>(target).kind != Food::Animal);
}

std::optional<Entity> World::FindFood(Entity id, double radius) const
{
	std::optional<Entity> result;
	auto center = m_organisms.Get<Position>(id);
	m_grid.Visit(m_organisms, center, radius, [&](Entity other, Position, double distance) {
		if (distance <= radius && CanEat(id, other))
		{
			result = other;
			radius = distance;
		}
	});
	return result;
}

bool World::Escape(Entity id, Position p, Velocity& velocity)
{
	if (!m_organisms.Has<Flee>(id))
	{
		return false;
	}
	auto flee = m_organisms.Get<Flee>(id);
	Position away{};
	bool danger = false;
	m_grid.Visit(m_organisms, p, flee.radius, [&](Entity other, Position threat, double) {
		if (CanEat(other, id))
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

void World::ChooseVelocity()
{
	auto& organisms = m_organisms;
	for (auto id : organisms.Select<Position, Energy, Movement, Velocity>())
	{
		auto p = organisms.Get<Position>(id);
		auto& velocity = organisms.Get<Velocity>(id);
		if (Escape(id, p, velocity))
		{
			continue;
		}
		auto speed = organisms.Get<Movement>(id).speed;
		auto energy = organisms.Get<Energy>(id);
		if (organisms.Has<Diet>(id) && energy.current < energy.maximum)
		{
			auto diet = organisms.Get<Diet>(id);
			if (auto target = FindFood(id, diet.sight))
			{
				auto food = organisms.Get<Position>(*target);
				velocity = Distance(p, food) <= diet.reach ? Velocity{} : Direction(food.x - p.x, food.y - p.y, speed);
				continue;
			}
		}
		if (velocity.remaining <= 0)
		{
			double angle = Random(2 * std::numbers::pi);
			velocity = { speed * std::cos(angle), speed * std::sin(angle), 2 };
		}
		velocity.remaining -= DT;
	}
}

void World::Move()
{
	for (auto id : m_organisms.Select<Position, Energy, Movement, Velocity>())
	{
		auto& p = m_organisms.Get<Position>(id);
		auto v = m_organisms.Get<Velocity>(id);
		auto next = Clamp({ p.x + v.x * DT, p.y + v.y * DT });
		auto& energy = m_organisms.Get<Energy>(id);
		energy.current = std::max(0., energy.current - Distance(p, next) * m_organisms.Get<Movement>(id).cost);
		p = next;
	}
}

void World::Feed()
{
	for (auto id : m_organisms.Select<Position, Diet, Energy>())
	{
		auto& energy = m_organisms.Get<Energy>(id);
		if (energy.current <= 0 || energy.current >= energy.maximum)
		{
			continue;
		}
		auto diet = m_organisms.Get<Diet>(id);
		if (auto target = FindFood(id, diet.reach))
		{
			auto& source = m_organisms.Get<Energy>(*target);
			double amount = std::min({ source.current, energy.maximum - energy.current, diet.rate * DT });
			source.current -= amount;
			energy.current += amount;
		}
	}
}
