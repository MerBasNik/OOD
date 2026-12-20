#include "World.h"
#include <numbers>

void World::CreateChild(Entity parent, Position p, double energy)
{
	auto& organisms = m_organisms;
	auto child = organisms.Clone(parent);
	organisms.Get<Position>(child) = p;
	organisms.Get<Energy>(child).current = energy;
	organisms.Get<Reproduction>(child).elapsed = 0;
	if (!organisms.Has<Movement>(child) && organisms.Has<Photosynthesis>(child) && Random(1) < m_mutationChance)
	{
		organisms.Add(child, Movement{ 3, 0.2 });
	}
	if (organisms.Has<Movement>(child))
	{
		organisms.Add(child, Velocity{});
	}
}

void World::Reproduce()
{
	constexpr int MAX_PLANTS = 4;
	std::array<int, Grid::ROWS * Grid::COLUMNS> density{};
	auto& organisms = m_organisms;
	auto isPlant = [&](Entity id) {
		return organisms.Has<FoodSource>(id) && organisms.Get<FoodSource>(id).kind == Food::Plant;
	};
	for (auto id : organisms.Select<Position, FoodSource>())
	{
		if (isPlant(id))
		{
			++density[Grid::Index(organisms.Get<Position>(id))];
		}
	}

	for (auto id : organisms.Select<Position, Energy, Reproduction>())
	{
		auto& reproduction = organisms.Get<Reproduction>(id);
		auto& energy = organisms.Get<Energy>(id);
		reproduction.elapsed += DT;
		if (reproduction.elapsed + 1e-9 < reproduction.interval || energy.current <= reproduction.threshold)
		{
			continue;
		}
		auto p = organisms.Get<Position>(id);
		bool division = reproduction.method == Method::Division;
		bool limited = isPlant(id);
		if (limited && division)
		{
			--density[Grid::Index(p)];
		}
		std::size_t count = division ? 2 : 1;
		std::vector<Position> positions;
		for (int attempt = 0; attempt < 12 && positions.size() < count; ++attempt)
		{
			double angle = Random(2 * std::numbers::pi);
			double radius = Random(reproduction.radius);
			Position next = Clamp({ p.x + radius * std::cos(angle), p.y + radius * std::sin(angle) });
			auto cell = Grid::Index(next);
			if (limited && density[cell] >= MAX_PLANTS)
			{
				continue;
			}
			positions.push_back(next);
			if (limited)
			{
				++density[cell];
			}
		}
		if (positions.size() != count)
		{
			for (auto next : positions)
			{
				--density[Grid::Index(next)];
			}
			if (limited && division)
			{
				++density[Grid::Index(p)];
			}
			continue;
		}
		energy.current /= 2;
		reproduction.elapsed = 0;
		for (auto next : positions)
		{
			CreateChild(id, next, energy.current);
		}
		if (division)
		{
			organisms.Destroy(id);
		}
	}
}
