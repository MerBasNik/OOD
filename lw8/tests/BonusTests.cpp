//
// Created by Вадим Патрушев on 30.12.2026.
//

#include "Camera.h"
#include "DebugLayers.h"
#include "Model/World.h"
#include <gtest/gtest.h>
#include <map>

TEST(IndexTest, ChangesMatchRebuildThroughCloningRelocationAndRemoval)
{
	Registry registry;
	Grid grid;
	registry.TrackChanges<Position>();
	auto verify = [&] {
		grid.Update(registry);
		Grid reference;
		reference.Rebuild(registry);
		auto contents = [](const Grid& index) {
			std::multimap<Entity, std::pair<int, int>> entries;
			for (int i = 0; i < Grid::COLUMNS; ++i)
			{
				index.Visit({ i * 10. + 5, 5 }, 4, [&](Entity id, Position p, double) {
					entries.emplace(id, std::pair{ i, int(p.x) });
				});
			}
			return entries;
		};
		EXPECT_EQ(contents(grid), contents(reference));
	};
	auto a = registry.CreateEntity();
	registry.AddComponent(a, Position{ 2, 5 });
	verify();
	registry.GetComponent<Position>(a).x = 7;
	verify();
	auto b = registry.CloneEntity(a);
	registry.GetComponent<Position>(b).x = 15;
	registry.GetComponent<Position>(a).x = 25;
	verify();
	registry.RemoveComponent<Position>(a);
	registry.AddComponent(a, Position{ 45, 5 });
	registry.DestroyEntity(b);
	registry.DestroyEntity(registry.CloneEntity(a));
	verify();
}

TEST(RegistryTest, IndexedLookupSurvivesGrowthAndDeletion)
{
	Registry registry;
	auto first = registry.CreateEntity();
	auto& value = registry.AddComponent(first, 1);
	for (int i = 0; i < 2000; ++i)
	{
		auto id = registry.CreateEntity();
		registry.AddComponent(id, i);
		if (i % 2)
		{
			registry.DestroyEntity(id);
		}
	}
	EXPECT_EQ(&value, registry.FindComponent<int>(first));
	EXPECT_EQ(registry.Select<int>().size(), 1001);
	registry.Each<int>([](Entity id, int n) { EXPECT_EQ(n, id == 1 ? 1 : id - 2); });
}

TEST(CameraTest, ZoomAnchorsCursorAndPanStaysInsideWorld)
{
	Camera camera;
	Position cursor{ 60, 40 };
	camera.ZoomAt(cursor, 2);
	EXPECT_EQ(camera.WorldPoint(cursor), cursor);
	camera.Step({ 500, 500 });
	EXPECT_EQ(camera.WorldPoint({ WIDTH, HEIGHT }), (Position{ WIDTH, HEIGHT }));
	camera.ZoomAt(cursor, 20);
	EXPECT_EQ(camera.Zoom(), 8);
	camera.ZoomAt(cursor, 0.01);
	EXPECT_EQ(camera.Zoom(), 1);
	EXPECT_EQ(camera.Origin(), Position{});
}

TEST(DebugTest, RadiiFollowComponentsAndIndependentSwitches)
{
	World world;
	auto id = world.CreateOrganism(Preset::Herbivore, { 10, 20 });
	auto& registry = world.GetRegistry();
	registry.GetComponent<Diet>(id).radius = 33;
	DebugLayers layers;
	auto read = [&] {
		std::vector<double> radii;
		layers.VisitRadii(registry, [&](Position p, double radius, auto) {
			EXPECT_EQ(p, (Position{ 10, 20 }));
			radii.push_back(radius);
		});
		return radii;
	};
	EXPECT_TRUE(read().empty());
	layers.radiusEat = layers.danger = true;
	EXPECT_EQ(read(), (std::vector<double>{ 33, 12 }));
	layers.radiusEat = false;
	layers.reach = true;
	registry.RemoveComponent<Flee>(id);
	EXPECT_EQ(read(), (std::vector<double>{ 2 }));
}

TEST(MutationTest, OnlyOffspringGainNewTraitsWhenEnabled)
{
	for (double chance : { 0., 1. })
	{
		World world(42, chance);
		auto parent = world.CreateOrganism(Preset::Plant, { 50, 50 });
		auto& r = world.GetRegistry();
		r.AddComponent(parent, Reproduction{ Method::Birth, 30, 0, 30 });
		world.Update();
		auto ids = r.Select<Photosynthesis>();
		ASSERT_EQ(ids.size(), 2);
		auto child = ids.back();
		EXPECT_EQ(r.GetComponent<Photosynthesis>(parent).rate, 2);
		EXPECT_EQ(r.GetComponent<Photosynthesis>(child).rate != 2, chance == 1);
		EXPECT_EQ(r.HasComponent<Toxicity>(child) || r.HasComponent<PoisonResistance>(child), chance == 1);
		EXPECT_FALSE(r.HasComponent<Toxicity>(parent));
		EXPECT_FALSE(r.HasComponent<PoisonResistance>(parent));
	}
}

TEST(PoisonTest, ResistanceChangesEnergyBalanceForDifferentFoods)
{
	for (auto food : { Preset::Plant, Preset::Herbivore })
	{
		for (double resistance : { 0., 0.5, 1. })
		{
			World world;
			auto source = world.CreateOrganism(food, { 20, 20 });
			auto eater = world.CreateOrganism(food == Preset::Plant ? Preset::Herbivore : Preset::Predator, { 20, 20 });
			auto& r = world.GetRegistry();
			r.AddComponent(source, Toxicity{});
			r.RemoveComponent<Motion>(source);
			r.RemoveComponent<Motion>(eater);
			r.RemoveComponent<Metabolism>(eater);
			if (resistance > 0)
			{
				r.AddComponent(eater, PoisonResistance{ resistance });
			}
			world.Update();
			EXPECT_DOUBLE_EQ(r.GetComponent<Energy>(eater).current, 70 + (2 * resistance - 1) * DT * r.GetComponent<Diet>(eater).rate);
		}
	}
}

TEST(BehaviorTest, CloserThreatOutweighsDistantThreat)
{
	World world;
	auto sheep = world.CreateOrganism(Preset::Herbivore, { 50, 50 });
	world.CreateOrganism(Preset::Predator, { 46, 50 });
	world.CreateOrganism(Preset::Predator, { 60, 50 });
	world.Update();
	EXPECT_GT(world.GetRegistry().GetComponent<Position>(sheep).x, 50);
}

TEST(BehaviorTest, RicherFoodCanOutweighShorterDistance)
{
	World world;
	auto sheep = world.CreateOrganism(Preset::Herbivore, { 50, 50 });
	auto near = world.CreateOrganism(Preset::Plant, { 46, 50 });
	world.GetRegistry().GetComponent<Energy>(near).current = 2;
	world.CreateOrganism(Preset::Plant, { 60, 50 });
	world.Update();
	EXPECT_GT(world.GetRegistry().GetComponent<Position>(sheep).x, 50);
}

TEST(IndexTest, CachedOffsetsSurviveRemovalAndCellCrossing)
{
	Registry registry;
	Grid grid;
	registry.TrackChanges<Position>();
	for (int i = 0; i < 80; ++i)
	{
		registry.AddComponent(registry.CreateEntity(), Position{ 1, 1 });
	}
	grid.Update(registry);
	for (int step = 0; step < 50; ++step)
	{
		registry.Each<Position>([](Entity id, Position& p) { p.x += 0.25 * (id % 7); });
		registry.DestroyEntity(step + 1);
		grid.Update(registry);
		int count = 0;
		grid.Visit({}, WIDTH, [&](Entity id, Position p, double) {
			EXPECT_EQ(p, std::as_const(registry).GetComponent<Position>(id));
			++count;
		});
		EXPECT_EQ(count, 79 - step);
	}
}

TEST(PoisonTest, ResistanceAlsoProtectsAgainstDelayedPoison)
{
	World world;
	auto wolf = world.CreateOrganism(Preset::Predator, { 30, 30 });
	auto sheep = world.CreateOrganism(Preset::Herbivore, { 30, 30 });
	auto& r = world.GetRegistry();
	r.AddComponent(wolf, PoisonResistance{});
	r.AddComponent(sheep, Mutated{});
	r.RemoveComponent<Motion>(sheep);
	r.GetComponent<Energy>(sheep).current = 1;
	world.Update();
	EXPECT_FALSE(r.HasComponent<Energy>(sheep));
	EXPECT_FALSE(r.HasComponent<PendingPoisoning>(wolf));
}
