//
// Created by Вадим Патрушев on 27.12.2026.
//

#ifndef OOD_WORLD_H
#define OOD_WORLD_H

#include "Components.h"
#include "Grid.h"
#include <random>

enum class Preset
{
	Plant,
	Herbivore,
	Predator
};

struct PopulationStats
{
	int total = 0;
	int plants = 0;
	int herbivores = 0;
	int predators = 0;
	int photosynthetic = 0;
	int moving = 0;
	int mutants = 0;
};

class World
{
public:
	static constexpr unsigned DEFAULT_SEED = 42;
	static constexpr double DEFAULT_MUTATION_CHANCE = 0.08;
	explicit World(unsigned seed = DEFAULT_SEED, double mutationChance = DEFAULT_MUTATION_CHANCE);
	Entity CreateOrganism(Preset preset, Position position);
	void Populate(int plants, int herbivores, int predators);
	void Update();
	PopulationStats GetPopulationStats() const;
	double GetTime() const
	{
		return m_steps * DT;
	}
	Registry& GetRegistry() noexcept
	{
		return m_registry;
	}
	const Registry& GetRegistry() const noexcept
	{
		return m_registry;
	}

private:
	double Random(double limit);
	Registry m_registry;
	Grid m_grid;
	std::mt19937 m_random;
	double m_mutationChance;
	unsigned long long m_steps = 0;
};
#endif
