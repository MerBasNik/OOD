#include "World.h"

World::World(unsigned seed, double mutationChance)
	: m_random(seed)
	, m_mutationChance(mutationChance)
{
}

double World::Random(double limit)
{
	return std::uniform_real_distribution<double>(0, limit)(m_random);
}

Entity World::Spawn(Preset preset, Position position)
{
	auto& organisms = m_organisms;
	auto id = organisms.Create();
	organisms.Add(id, Clamp(position));
	if (preset == Preset::Plant)
	{
		organisms.Add(id, Energy{ 35, 80 });
		organisms.Add(id, FoodSource{ Food::Plant });
		organisms.Add(id, Photosynthesis{ 4 });
		organisms.Add(id, Reproduction{ Method::Division, 60, 8, 12 });
		return id;
	}
	bool predator = preset == Preset::Predator;
	organisms.Add(id, Energy{ 65, 120 });
	organisms.Add(id, FoodSource{ Food::Animal });
	organisms.Add(id, Metabolism{ 1 });
	organisms.Add(id, Movement{ predator ? 10. : 6., 0.15 });
	organisms.Add(id, Velocity{});
	organisms.Add(id, Reproduction{ Method::Birth, 90, 10, 5 });
	if (predator)
	{
		organisms.Add(id, Diet{ Food::Animal, 24, 2.5, 35 });
	}
	else
	{
		organisms.Add(id, Diet{ Food::Plant, 18, 2, 18 });
		organisms.Add(id, Flee{ 12, 9 });
	}
	return id;
}

void World::Populate(int plants, int herbivores, int predators)
{
	auto add = [&](Preset preset, int count) {
		for (int i = 0; i < count; ++i)
		{
			Spawn(preset, { Random(WIDTH), Random(HEIGHT) });
		}
	};
	add(Preset::Plant, plants);
	add(Preset::Herbivore, herbivores);
	add(Preset::Predator, predators);
}

void World::UpdateEnergy()
{
	for (auto id : m_organisms.Select<Energy, Photosynthesis>())
	{
		auto& energy = m_organisms.Get<Energy>(id);
		energy.current = std::min(energy.maximum, energy.current + m_organisms.Get<Photosynthesis>(id).rate * DT);
	}
	for (auto id : m_organisms.Select<Energy, Metabolism>())
	{
		auto& energy = m_organisms.Get<Energy>(id);
		energy.current = std::max(0., energy.current - m_organisms.Get<Metabolism>(id).rate * DT);
	}
}

void World::RemoveDead()
{
	for (auto id : m_organisms.Select<Energy>())
	{
		if (m_organisms.Get<Energy>(id).current <= 0)
		{
			m_organisms.Destroy(id);
		}
	}
}

void World::Step()
{
	RemoveDead();
	UpdateEnergy();
	RemoveDead();
	m_grid.Rebuild(m_organisms);
	ChooseVelocity();
	Move();
	RemoveDead();
	m_grid.Rebuild(m_organisms);
	Feed();
	RemoveDead();
	Reproduce();
	++m_steps;
}
