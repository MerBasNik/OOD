#include "Model/World.h"
#include <chrono>
#include <iostream>

int main()
{
	using Clock = std::chrono::steady_clock;
	constexpr int STEPS = 10;
	for (int count : { 100, 1000, 10000 })
	{
		World world;
		world.Populate(count * 7 / 10, count / 5, count / 10);
		auto& organisms = world.GetOrganisms();
		for (auto id : organisms.Select<Photosynthesis, Energy>())
		{
			organisms.Get<Energy>(id).current = 70;
		}
		auto start = Clock::now();
		for (int i = 0; i < STEPS; ++i)
		{
			world.Step();
		}
		std::chrono::duration<double, std::milli> elapsed = Clock::now() - start;
		std::cout << count << " -> " << world.GetOrganisms().Select<>().size() << ": " << elapsed.count() / STEPS << " ms\n";
	}
}
