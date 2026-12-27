//
// Created by Вадим Патрушев on 27.12.2026.
//

#include "World.h"
#include "Systems/Systems.h"

World::World(unsigned seed, double mutationChance)
	: m_random(seed)
	, m_mutationChance(mutationChance)
{
}

double World::Random(double limit)
{
	return std::uniform_real_distribution<double>(0, limit)(m_random);
}

Entity World::CreateOrganism(Preset preset, Position position)
{
	auto& registry = m_registry;
	auto entity = registry.CreateEntity();
	registry.AddComponent(entity, Clamp(position));
	registry.AddComponent(entity, Energy{});
	if (preset == Preset::Plant)
	{
		registry.AddComponent(entity, FoodSource{ Food::Plant });
		registry.AddComponent(entity, Photosynthesis{ 2 });
		registry.AddComponent(entity, Reproduction{ Method::Division, 60, 8 });
		return entity;
	}
	bool predator = preset == Preset::Predator;
	registry.AddComponent(entity, Orientation{});
	registry.AddComponent(entity, Trail{});
	registry.AddComponent(entity, FoodSource{ Food::Animal });
	registry.AddComponent(entity, Metabolism{ 3 });
	registry.AddComponent(entity, Motion{ predator ? 15. : 10., 0.2 });
	registry.AddComponent(entity, Velocity{});
	registry.AddComponent(entity, Reproduction{ Method::Birth, 90, 20 });
	if (predator)
	{
		registry.AddComponent(entity, Diet{ Food::Animal, 24, 2.5, 35 });
	}
	else
	{
		registry.AddComponent(entity, Diet{ Food::Plant, 18, 2, 18 });
		registry.AddComponent(entity, Flee{ 12, 13 });
	}
	return entity;
}

void World::Populate(int plants, int herbivores, int predators)
{
	auto add = [&](Preset preset, int count) {
		for (int i = 0; i < count; ++i)
		{
			CreateOrganism(preset, { Random(WIDTH), Random(HEIGHT) });
		}
	};
	add(Preset::Plant, plants);
	add(Preset::Herbivore, herbivores);
	add(Preset::Predator, predators);
}

PopulationStats World::GetPopulationStats() const
{
	PopulationStats stats;
	m_registry.Each<Energy>([&](Entity entity, const Energy& energy) {
		if (energy.current <= 0)
		{
			return;
		}
		++stats.total;
		const auto* source = m_registry.FindComponent<FoodSource>(entity);
		stats.plants += source && source->kind == Food::Plant;
		if (auto diet = m_registry.FindComponent<Diet>(entity))
		{
			stats.herbivores += diet->kind == Food::Plant;
			stats.predators += diet->kind == Food::Animal;
		}
		stats.photosynthetic += m_registry.HasComponent<Photosynthesis>(entity);
		stats.moving += m_registry.HasComponent<Motion>(entity);
		stats.mutants += m_registry.HasComponent<Mutated>(entity);
	});
	return stats;
}

void World::Update()
{
	UpdateLifetime(m_registry);
	UpdateEnergy(m_registry);
	UpdateLifetime(m_registry);
	m_grid.Rebuild(m_registry);
	UpdateVelocity(m_registry, m_grid, m_random);
	UpdateMovement(m_registry);
	UpdateLifetime(m_registry);
	m_grid.Rebuild(m_registry);
	UpdateFeeding(m_registry, m_grid);
	UpdateLifetime(m_registry);
	UpdateReproduction(m_registry, m_random, m_mutationChance);
	++m_steps;
}
