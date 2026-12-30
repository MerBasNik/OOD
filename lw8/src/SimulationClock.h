//
// Created by Вадим Патрушев on 27.12.2026.
//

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
		while (m_accumulator + STEP_TOLERANCE >= DT)
		{
			world.Update();
			m_accumulator -= DT;
		}
	}
	bool paused = true;
	double speed = 1;

private:
	static constexpr auto STEP_TOLERANCE = 1e-10;
	double m_accumulator = 0;
};
#endif
