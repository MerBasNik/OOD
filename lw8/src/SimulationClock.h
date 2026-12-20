#ifndef OOD_SIMULATION_CLOCK_H
#define OOD_SIMULATION_CLOCK_H

#include "Model/World.h"

class SimulationClock
{
public:
	void Advance(World& world, double seconds)
	{
		if (paused)
		{
			return;
		}
		m_accumulator += seconds * speed;
		while (m_accumulator + 1e-10 >= DT)
		{
			world.Step();
			m_accumulator -= DT;
		}
	}
	bool paused = true;
	double speed = 1;

private:
	double m_accumulator = 0;
};
#endif
