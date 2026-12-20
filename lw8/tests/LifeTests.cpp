#include "SimulationClock.h"
#include <gtest/gtest.h>

TEST(RegistryTest, SelectionTracksComposition)
{
	Registry<int, double> registry;
	auto id = registry.Create();
	registry.Add(id, 1);
	EXPECT_TRUE((registry.Select<int, double>().empty()));
	registry.Add(id, 2.);
	EXPECT_EQ((registry.Select<int, double>()), std::vector<Entity>{ id });
	registry.Remove<double>(id);
	EXPECT_TRUE((registry.Select<int, double>().empty()));
	EXPECT_EQ(registry.Get<int>(id), 1);
	registry.Destroy(id);
	EXPECT_FALSE(registry.Has<int>(id));
	EXPECT_NE(id, registry.Create());
}

class LifeTest : public testing::Test
{
protected:
	World world{ 42, 1 };
	Organisms& organisms = world.GetOrganisms();
	Entity Spawn(Preset preset, Position p = { 50, 50 })
	{
		return world.Spawn(preset, p);
	}
	double& EnergyOf(Entity id) { return organisms.Get<Energy>(id).current; }
	Position& Point(Entity id) { return organisms.Get<Position>(id); }
	void Freeze(Entity id)
	{
		organisms.Remove<Movement>(id);
		organisms.Remove<Metabolism>(id);
		organisms.Remove<Photosynthesis>(id);
	}
};

TEST_F(LifeTest, PhotosynthesisRespectsBoundsAndDeath)
{
	auto id = Spawn(Preset::Plant);
	world.Step();
	EXPECT_DOUBLE_EQ(EnergyOf(id), 35 + 4 * DT);
	EnergyOf(id) = 79.99;
	world.Step();
	EXPECT_EQ(EnergyOf(id), 80);
	EnergyOf(id) = 0;
	world.Step();
	EXPECT_TRUE(organisms.Select<>().empty());
}

TEST_F(LifeTest, GridFiltersByDistanceAndRebuilds)
{
	Grid grid;
	auto near = Spawn(Preset::Plant, { 10, 5 });
	auto far = Spawn(Preset::Plant, { 1, 5 });
	auto search = [&] {
		grid.Rebuild(organisms);
		std::vector<Entity> ids;
		grid.Visit(organisms, { 9, 5 }, 1, [&](Entity id, Position, double) { ids.push_back(id); });
		return ids;
	};
	EXPECT_EQ(search(), std::vector<Entity>{ near });
	Point(far) = { 9, 5 };
	organisms.Destroy(near);
	EXPECT_EQ(search(), std::vector<Entity>{ far });
}

TEST_F(LifeTest, MovementChargesOnlyDistanceInsideWorld)
{
	auto id = Spawn(Preset::Herbivore);
	organisms.Remove<Metabolism>(id);
	for (auto start : { Position{ 0.1, 50 }, Position{ WIDTH - 0.1, 50 }, Position{ 50, 0.1 }, Position{ 50, HEIGHT - 0.1 } })
	{
		Point(id) = start;
		organisms.Get<Velocity>(id) = { (start.x - 50) * 2, (start.y - 50) * 2, 1 };
		auto before = EnergyOf(id);
		world.Step();
		EXPECT_EQ(Point(id), Clamp(Point(id)));
		EXPECT_NEAR(EnergyOf(id), before - Distance(start, Point(id)) * 0.15, 1e-10);
	}
}

TEST_F(LifeTest, FeedingUsesPositionAfterMovement)
{
	auto eater = Spawn(Preset::Herbivore, { 7.8, 50 });
	auto food = Spawn(Preset::Plant, { 10, 50 });
	Freeze(food);
	world.Step();
	EXPECT_NEAR(Point(eater).x, 8.1, 1e-9);
	EXPECT_DOUBLE_EQ(EnergyOf(food), 35 - 18 * DT);
	EXPECT_DOUBLE_EQ(EnergyOf(eater), 65 - DT - 0.3 * 0.15 + 18 * DT);
}

TEST_F(LifeTest, ConsumersShareLimitedEnergy)
{
	auto a = Spawn(Preset::Herbivore);
	auto b = Spawn(Preset::Herbivore);
	auto food = Spawn(Preset::Plant);
	Freeze(a);
	Freeze(b);
	Freeze(food);
	EnergyOf(a) = 119.75;
	EnergyOf(food) = 0.75;
	world.Step();
	EXPECT_EQ(EnergyOf(a), 120);
	EXPECT_EQ(EnergyOf(b), 65.5);
	EXPECT_FALSE(organisms.Has<Energy>(food));
}

TEST_F(LifeTest, PredatorsCannotEatPlantsOrEachOther)
{
	auto a = Spawn(Preset::Predator);
	auto b = Spawn(Preset::Predator);
	auto plant = Spawn(Preset::Plant);
	Freeze(a);
	Freeze(b);
	Freeze(plant);
	world.Step();
	EXPECT_EQ(EnergyOf(a), 65);
	EXPECT_EQ(EnergyOf(b), 65);
	EXPECT_EQ(EnergyOf(plant), 35);
	auto prey = Spawn(Preset::Herbivore);
	Freeze(prey);
	world.Step();
	EXPECT_DOUBLE_EQ(EnergyOf(prey), 65 - 2 * 35 * DT + 18 * DT);
	EXPECT_DOUBLE_EQ(EnergyOf(plant), 35 - 18 * DT);
}

TEST_F(LifeTest, EscapeOverridesFoodAndCombinesThreats)
{
	auto id = Spawn(Preset::Herbivore);
	Spawn(Preset::Plant, { 45, 50 });
	Spawn(Preset::Predator, { 46, 50 });
	world.Step();
	EXPECT_GT(Point(id).x, 50);
	Spawn(Preset::Predator, { 51, 46 });
	world.Step();
	EXPECT_GT(Point(id).x, 50 + 9 * DT);
	EXPECT_GT(Point(id).y, 50);
}

TEST_F(LifeTest, OppositeThreatsGiveNonzeroEscape)
{
	auto id = Spawn(Preset::Herbivore);
	Spawn(Preset::Predator, { 45, 50 });
	Spawn(Preset::Predator, { 55, 50 });
	world.Step();
	EXPECT_NEAR(Distance(Point(id), { 50, 50 }), 9 * DT, 1e-9);
}

TEST_F(LifeTest, DivisionRequiresTimeAndEnergy)
{
	auto id = Spawn(Preset::Plant, { 0, 0 });
	Freeze(id);
	auto& reproduction = organisms.Get<Reproduction>(id);
	reproduction.interval = 2 * DT;
	EnergyOf(id) = 70;
	world.Step();
	EXPECT_EQ(organisms.Select<>().size(), 1);
	EnergyOf(id) = 60;
	world.Step();
	EXPECT_EQ(organisms.Select<>().size(), 1);
	EnergyOf(id) = 70;
	world.Step();
	EXPECT_FALSE(organisms.Has<Energy>(id));
	ASSERT_EQ(organisms.Select<>().size(), 2);
	for (auto child : organisms.Select<>())
	{
		EXPECT_EQ(EnergyOf(child), 35);
		EXPECT_EQ(Clamp(Point(child)), Point(child));
		EXPECT_LE(Distance(Point(child), { 0, 0 }), 12);
	}
}

TEST_F(LifeTest, CrowdedCellDefersDivision)
{
	auto id = Spawn(Preset::Plant);
	Freeze(id);
	EnergyOf(id) = 70;
	auto& reproduction = organisms.Get<Reproduction>(id);
	reproduction.interval = 0;
	reproduction.radius = 0;
	for (int i = 0; i < 3; ++i)
	{
		Spawn(Preset::Plant);
	}
	world.Step();
	EXPECT_EQ(EnergyOf(id), 70);
	EXPECT_EQ(organisms.Select<>().size(), 4);
}

TEST_F(LifeTest, BirthMutatesOnlyChildAndEnablesMovement)
{
	auto id = Spawn(Preset::Plant);
	organisms.Add(id, Reproduction{ Method::Birth, 30, DT, 1 });
	world.Step();
	ASSERT_EQ(organisms.Select<>().size(), 2);
	ASSERT_EQ(organisms.Select<Movement>().size(), 1);
	EXPECT_FALSE(organisms.Has<Movement>(id));
	auto child = organisms.Select<Movement>().front();
	EXPECT_TRUE(organisms.Has<Photosynthesis>(child));
	EXPECT_TRUE(organisms.Has<Reproduction>(child));
	EXPECT_EQ(organisms.Get<FoodSource>(child).kind, Food::Plant);
	EXPECT_DOUBLE_EQ(EnergyOf(id) + EnergyOf(child), 35 + 4 * DT);
	auto before = Point(child);
	world.Step();
	EXPECT_GT(Distance(before, Point(child)), 0);
}

TEST(TimeTest, FrameRateAndSpeedDoNotChangeSteps)
{
	World a, b;
	a.Populate(40, 10, 2);
	b.Populate(40, 10, 2);
	SimulationClock slow, fast;
	slow.Advance(a, 1);
	EXPECT_EQ(a.GetTime(), 0);
	slow.paused = fast.paused = false;
	fast.speed = 2;
	for (int i = 0; i < 1000; ++i)
	{
		slow.Advance(a, 0.01);
	}
	for (int i = 0; i < 100; ++i)
	{
		fast.Advance(b, 0.05);
	}
	EXPECT_DOUBLE_EQ(a.GetTime(), 10);
	EXPECT_EQ(a.GetTime(), b.GetTime());
	auto& first = a.GetOrganisms();
	auto& second = b.GetOrganisms();
	ASSERT_EQ(first.Select<>(), second.Select<>());
	for (auto id : first.Select<>())
	{
		EXPECT_EQ(first.Get<Position>(id), second.Get<Position>(id));
		EXPECT_EQ(first.Get<Energy>(id).current, second.Get<Energy>(id).current);
		EXPECT_EQ(first.Has<Movement>(id), second.Has<Movement>(id));
	}
}
