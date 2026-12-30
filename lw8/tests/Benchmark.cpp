//
// Created by Вадим Патрушев on 27.12.2026.
//

#include "Model/World.h"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <map>

constexpr auto QUERY_STEPS = 200;
constexpr auto WORLD_STEPS = 10;
constexpr auto PLACEMENT_SEED = 42;
constexpr auto BENCHMARK_MOTION = Motion{ 10, 0.2 };

static double checksum = 0;

static double Time(const int steps, auto run)
{
	using Clock = std::chrono::steady_clock;
	const auto start = Clock::now();
	for (int step = 0; step < steps; ++step)
	{
		run();
	}
	std::chrono::duration<double, std::milli> elapsed = Clock::now() - start;
	return elapsed.count() / steps;
}

static double MeasureGrid(const int count, const bool incremental)
{
	Grid grid;
	Registry registry;
	if (incremental)
	{
		registry.TrackChanges<Position>();
	}
	std::mt19937 random(PLACEMENT_SEED);
	for (int i = 0; i < count; ++i)
	{
		auto id = registry.CreateEntity();
		registry.AddComponent(id, Position{ std::uniform_real_distribution<double>(0, WIDTH)(random), std::uniform_real_distribution<double>(0, HEIGHT)(random) });
		if (i % 10 < 3)
		{
			registry.AddComponent(id, BENCHMARK_MOTION);
		}
	}
	auto sync = [&] {
		if (incremental)
		{
			grid.Update(registry);
		}
		else
		{
			grid.Rebuild(registry);
		}
	};
	sync();
	const auto result = Time(QUERY_STEPS, [&] {
		sync();
		registry.Each<Motion, Position>([](Entity, const Motion& motion, Position& p) {
			p.x = std::fmod(p.x + motion.speed * DT, WIDTH);
		});
		sync();
	});
	grid.Visit({}, WIDTH + HEIGHT, [](Entity, Position p, double) { checksum += p.x; });
	return result;
}

static void MeasureQuery(const Registry& registry)
{
	std::map<Entity, Position> positions;
	std::map<Entity, Energy> energies;
	registry.Each<Position, Energy>([&](Entity id, Position p, Energy e) {
		positions.emplace(id, p);
		energies.emplace(id, e);
	});
	auto tree = Time(QUERY_STEPS, [&] {
		double sum = 0;
		for (auto [id, p] : positions)
		{
			if (auto it = energies.find(id); it != energies.end())
			{
				sum += it->second.current * p.x;
			}
		}
		checksum += sum;
	});
	auto indexed = Time(QUERY_STEPS, [&] {
		double sum = 0;
		registry.Each<Position, Energy>([&](Entity, Position p, Energy e) { sum += e.current * p.x; });
		checksum += sum;
	});
	std::cout << tree << " " << indexed << " ";
}

int main()
{
	std::cout << "N rebuild incremental map indexed world_step final_N (ms)\n"
			  << std::fixed << std::setprecision(6);
	for (int count : { 100, 1000, 10000 })
	{
		World world;
		world.Populate(count * 7 / 10, count / 5, count / 10);
		std::cout << count << " " << MeasureGrid(count, false) << " " << MeasureGrid(count, true) << " ";
		MeasureQuery(world.GetRegistry());
		auto elapsed = Time(WORLD_STEPS, [&] { world.Update(); });
		std::cout << elapsed << " " << world.GetRegistry().Select<>().size() << "\n";
	}
	std::cout << "Checksum: " << checksum << "\n";
}
