//
// Created by Вадим Патрушев on 27.12.2026.
//

#include "World.h"
#include "Systems/Systems.h"

constexpr auto PLANT_PHOTOSYNTHESIS = Photosynthesis{ 2 };
constexpr auto ANIMAL_METABOLISM = Metabolism{ 3 };
constexpr auto PREDATOR_DIET = Diet{ Food::Animal, 24, 4, 35 };
constexpr auto HERBIVORE_DIET = Diet{ Food::Plant, 18, 2, 18 };
constexpr auto HERBIVORE_ESCAPE = Flee{ 12, 12 };
constexpr auto DIVISION_THRESHOLD = 60;
constexpr auto DIVISION_INTERVAL = 8;
constexpr auto PREDATOR_SPEED = 16.;
constexpr auto HERBIVORE_SPEED = 8.;
constexpr auto MOVEMENT_COST = 0.2;
constexpr auto PREDATOR_BIRTH_THRESHOLD = 50.;
constexpr auto HERBIVORE_BIRTH_THRESHOLD = 70.;
constexpr auto PREDATOR_BIRTH_INTERVAL = 12.;
constexpr auto HERBIVORE_BIRTH_INTERVAL = 20.;

World::World(const unsigned seed, const double mutationChance)
	: m_random(seed)
	, m_mutationChance(mutationChance)
{
	m_registry.TrackChanges<Position>();
}

double World::Random(const double limit)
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
		registry.AddComponent(entity, PLANT_PHOTOSYNTHESIS);
		registry.AddComponent(entity, Reproduction{ Method::Division, DIVISION_THRESHOLD, DIVISION_INTERVAL });
		return entity;
	}
	bool predator = preset == Preset::Predator;
	registry.AddComponent(entity, Orientation{});
	registry.AddComponent(entity, Trail{});
	registry.AddComponent(entity, FoodSource{ Food::Animal });
	registry.AddComponent(entity, ANIMAL_METABOLISM);
	registry.AddComponent(entity, Motion{ predator ? PREDATOR_SPEED : HERBIVORE_SPEED, MOVEMENT_COST });
	registry.AddComponent(entity, Velocity{});
	registry.AddComponent(entity, Reproduction{ Method::Birth, predator ? PREDATOR_BIRTH_THRESHOLD : HERBIVORE_BIRTH_THRESHOLD, predator ? PREDATOR_BIRTH_INTERVAL : HERBIVORE_BIRTH_INTERVAL });
	if (predator)
	{
		registry.AddComponent(entity, PREDATOR_DIET);
	}
	else
	{
		registry.AddComponent(entity, HERBIVORE_DIET);
		registry.AddComponent(entity, HERBIVORE_ESCAPE);
	}
	return entity;
}

void World::Populate(const int plants, const int herbivores, const int predators)
{
	auto add = [&](const Preset preset, const int count) {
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
	m_registry.Each<Energy>([&](const Entity entity, const Energy& energy) {
		if (energy.current <= 0)
		{
			return;
		}
		++stats.total;
		const auto* source = m_registry.FindComponent<FoodSource>(entity);
		stats.plants += source && source->kind == Food::Plant;
		if (const auto diet = m_registry.FindComponent<Diet>(entity))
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
	m_grid.Update(m_registry);
	UpdateVelocity(m_registry, m_grid, m_random);
	UpdateMovement(m_registry);
	UpdateLifetime(m_registry);
	m_grid.Update(m_registry);
	UpdateFeeding(m_registry, m_grid);
	UpdateLifetime(m_registry);
	m_grid.Update(m_registry);
	UpdateReproduction(m_registry, m_grid, m_random, m_mutationChance);
	++m_steps;
}
