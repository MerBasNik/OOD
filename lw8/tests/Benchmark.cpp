//
// Created by Вадим Патрушев on 27.12.2026.
//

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
		auto start = Clock::now();
		for (int i = 0; i < STEPS; ++i)
		{
			world.Update();
		}
		std::chrono::duration<double, std::milli> elapsed = Clock::now() - start;
		std::cout << count << " -> " << world.GetRegistry().Select<>().size() << ": " << elapsed.count() / STEPS << " ms\n";
	}
}
