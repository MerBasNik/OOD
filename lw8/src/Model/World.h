#ifndef OOD_WORLD_H
#define OOD_WORLD_H

#include "Grid.h"
#include <random>

enum class Preset
{
	Plant,
	Herbivore,
	Predator
};
class World
{
public:
	explicit World(unsigned seed = 42, double mutationChance = 0.08);
	Entity Spawn(Preset preset, Position position);
	void Populate(int plants, int herbivores, int predators);
	void Step();
	double GetTime() const { return m_steps * DT; }
	Organisms& GetOrganisms() { return m_organisms; }
	const Organisms& GetOrganisms() const { return m_organisms; }

private:
	double Random(double limit);
	void UpdateEnergy();
	void ChooseVelocity();
	bool Escape(Entity id, Position p, Velocity& velocity);
	bool CanEat(Entity eater, Entity target) const;
	std::optional<Entity> FindFood(Entity id, double radius) const;
	void Move();
	void Feed();
	void Reproduce();
	void CreateChild(Entity parent, Position p, double energy);
	void RemoveDead();

	Organisms m_organisms;
	Grid m_grid;
	std::mt19937 m_random;
	double m_mutationChance;
	unsigned long long m_steps = 0;
};
#endif
