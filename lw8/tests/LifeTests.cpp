//
// Created by Вадим Патрушев on 27.12.2026.
//

#include "SimulationClock.h"
#include <gtest/gtest.h>

TEST(RegistryTest, SelectionTracksComposition)
{
	Registry registry;
	auto entity = registry.CreateEntity();
	registry.AddComponent(entity, 1);
	EXPECT_TRUE((registry.Select<int, double>().empty()));
	registry.AddComponent(entity, 2.);
	EXPECT_EQ((registry.Select<int, double>()), std::vector<Entity>{ entity });
	registry.RemoveComponent<double>(entity);
	EXPECT_TRUE((registry.Select<int, double>().empty()));
	EXPECT_EQ(registry.GetComponent<int>(entity), 1);
	registry.DestroyEntity(entity);
	EXPECT_FALSE(registry.HasComponent<int>(entity));
	EXPECT_NE(entity, registry.CreateEntity());
}

TEST(RegistryTest, ClonePreservesCustomComponentsIndependently)
{
	struct Age
	{
		int years;
	};
	Registry registry;
	auto parent = registry.CreateEntity();
	registry.AddComponent(parent, Age{ 4 });
	auto child = registry.CloneEntity(parent);
	registry.GetComponent<Age>(child).years++;
	EXPECT_EQ(registry.GetComponent<Age>(parent).years, 4);
	registry.DestroyEntity(parent);
	EXPECT_EQ(registry.FindComponent<Age>(parent), nullptr);
	EXPECT_EQ(registry.GetComponent<Age>(child).years, 5);
	EXPECT_THROW(registry.AddComponent(parent, Age{}), std::out_of_range);
}

class LifeTest : public testing::Test
{
protected:
	World world{ 42, 1 };
	Registry& registry = world.GetRegistry();
	Entity CreateOrganism(Preset preset, Position p = { 50, 50 })
	{
		return world.CreateOrganism(preset, p);
	}
	double& EnergyOf(Entity entity) { return registry.GetComponent<Energy>(entity).current; }
	Position& Point(Entity entity) { return registry.GetComponent<Position>(entity); }
	void Freeze(Entity entity)
	{
		registry.RemoveComponent<Motion>(entity);
		registry.RemoveComponent<Metabolism>(entity);
		registry.RemoveComponent<Photosynthesis>(entity);
	}
};

TEST_F(LifeTest, AllPresetsStartAtSeventyPercent)
{
	for (auto preset : { Preset::Plant, Preset::Herbivore, Preset::Predator })
	{
		auto entity = CreateOrganism(preset);
		EXPECT_EQ(EnergyOf(entity), 70);
		EXPECT_EQ(registry.GetComponent<Energy>(entity).maximum, 100);
	}
}

TEST_F(LifeTest, FacingSurvivesStopAndTracksFade)
{
	auto wolf = CreateOrganism(Preset::Predator);
	auto sheep = CreateOrganism(Preset::Herbivore, { 44, 50 });
	Freeze(sheep);
	for (int i = 0; i < 5; ++i)
	{
		world.Update();
	}
	auto stopped = Point(wolf);
	auto& trail = registry.GetComponent<Trail>(wolf);
	EXPECT_GT(trail.prints.front().remaining, 0);
	for (int i = 0; i < 30; ++i)
	{
		world.Update();
	}
	EXPECT_EQ(Point(wolf), stopped);
	EXPECT_TRUE(registry.GetComponent<Orientation>(wolf).facingLeft);
	for (auto& print : trail.prints)
	{
		EXPECT_EQ(print.remaining, 0);
	}
}

TEST_F(LifeTest, PhotosynthesisRespectsBoundsAndDeath)
{
	auto entity = CreateOrganism(Preset::Plant);
	EnergyOf(entity) = 35;
	world.Update();
	EXPECT_DOUBLE_EQ(EnergyOf(entity), 35 + registry.GetComponent<Photosynthesis>(entity).rate * DT);
	EnergyOf(entity) = 99.99;
	world.Update();
	EXPECT_EQ(EnergyOf(entity), 100);
	EnergyOf(entity) = 0;
	world.Update();
	EXPECT_TRUE(registry.Select<>().empty());
}

TEST_F(LifeTest, GridFiltersByDistanceAndRebuilds)
{
	Grid grid;
	auto near = CreateOrganism(Preset::Plant, { 10, 5 });
	auto far = CreateOrganism(Preset::Plant, { 1, 5 });
	auto search = [&] {
		grid.Rebuild(registry);
		std::vector<Entity> ids;
		grid.Visit(registry, { 9, 5 }, 1, [&](Entity entity, Position, double) { ids.push_back(entity); });
		return ids;
	};
	EXPECT_EQ(search(), std::vector<Entity>{ near });
	Point(far) = { 9, 5 };
	registry.DestroyEntity(near);
	EXPECT_EQ(search(), std::vector<Entity>{ far });
}

TEST_F(LifeTest, MovementChargesOnlyDistanceInsideWorld)
{
	auto entity = CreateOrganism(Preset::Herbivore);
	registry.RemoveComponent<Metabolism>(entity);
	for (auto start : { Position{ 0.1, 50 }, Position{ WIDTH - 0.1, 50 }, Position{ 50, 0.1 }, Position{ 50, HEIGHT - 0.1 } })
	{
		Point(entity) = start;
		registry.GetComponent<Velocity>(entity) = { (start.x - 50) * 2, (start.y - 50) * 2, 1 };
		auto before = EnergyOf(entity);
		world.Update();
		EXPECT_EQ(Point(entity), Clamp(Point(entity)));
		EXPECT_NEAR(EnergyOf(entity), before - Distance(start, Point(entity)) * registry.GetComponent<Motion>(entity).cost, 1e-10);
	}
}

TEST_F(LifeTest, FeedingUsesPositionAfterMovement)
{
	auto eater = CreateOrganism(Preset::Herbivore, { 7.8, 50 });
	auto food = CreateOrganism(Preset::Plant, { 10, 50 });
	Freeze(food);
	EnergyOf(eater) = 65;
	EnergyOf(food) = 35;
	const auto motion = registry.GetComponent<Motion>(eater);
	const double distance = motion.speed * DT;
	const double metabolism = registry.GetComponent<Metabolism>(eater).rate * DT;
	const double intake = registry.GetComponent<Diet>(eater).rate * DT;
	world.Update();
	EXPECT_NEAR(Point(eater).x, 7.8 + distance, 1e-9);
	EXPECT_DOUBLE_EQ(EnergyOf(food), 35 - intake);
	EXPECT_DOUBLE_EQ(EnergyOf(eater), 65 - metabolism - distance * motion.cost + intake);
}

TEST_F(LifeTest, MutatedSheepPoisonsWolfWithoutIncreasingSpeed)
{
	auto plant = CreateOrganism(Preset::Plant);
	registry.AddComponent(plant, Mutated{});
	EnergyOf(plant) = 0.5;
	auto sheep = CreateOrganism(Preset::Herbivore);
	world.Update();
	EXPECT_TRUE(registry.HasComponent<Mutated>(sheep));
	EXPECT_FALSE(registry.HasComponent<Photosynthesis>(sheep));
	auto wolf = CreateOrganism(Preset::Predator);
	EXPECT_FALSE(registry.HasComponent<Energy>(plant));
	Freeze(wolf);
	Freeze(sheep);
	EnergyOf(wolf) = 98;
	EnergyOf(sheep) = 2;
	world.Update();
	EXPECT_DOUBLE_EQ(EnergyOf(wolf), 99.75);
	EXPECT_DOUBLE_EQ(EnergyOf(sheep), 0.25);
	EXPECT_FALSE(registry.HasComponent<PendingPoisoning>(wolf));
	EXPECT_FALSE(registry.HasComponent<Poisoning>(wolf));
	world.Update();
	EXPECT_DOUBLE_EQ(EnergyOf(wolf), 100);
	EXPECT_FALSE(registry.HasComponent<Energy>(sheep));
	ASSERT_TRUE(registry.HasComponent<PendingPoisoning>(wolf));
	for (int i = 0; i < 19; ++i)
	{
		world.Update();
	}
	EXPECT_FALSE(registry.HasComponent<Poisoning>(wolf));
	world.Update();
	ASSERT_TRUE(registry.HasComponent<Poisoning>(wolf));
	EXPECT_FALSE(registry.HasComponent<PendingPoisoning>(wolf));
	EXPECT_DOUBLE_EQ(EnergyOf(wolf), 100);
	EXPECT_FALSE(registry.HasComponent<Mutated>(wolf));
	registry.GetComponent<Reproduction>(wolf).interval = 0;
	auto before = EnergyOf(wolf);
	world.Update();
	EXPECT_NEAR(EnergyOf(wolf), before - 12 * DT, 1e-9);
	EXPECT_EQ(registry.Select<Diet>().size(), 1);
	for (int i = 1; i < 100; ++i)
	{
		world.Update();
	}
	EXPECT_FALSE(registry.HasComponent<Poisoning>(wolf));
	EXPECT_NEAR(EnergyOf(wolf), before - 60, 1e-8);
}

TEST_F(LifeTest, PoisonousSheepStillNeedsPlantsAndPassesMutationToOffspring)
{
	auto plant = CreateOrganism(Preset::Plant);
	registry.AddComponent(plant, Mutated{});
	EnergyOf(plant) = 0.5;
	auto sheep = CreateOrganism(Preset::Herbivore);
	world.Update();
	ASSERT_TRUE(registry.HasComponent<Mutated>(sheep));
	EXPECT_FALSE(registry.HasComponent<Energy>(plant));
	EXPECT_EQ(world.GetPopulationStats().photosynthetic, 0);
	auto before = EnergyOf(sheep);
	world.Update();
	EXPECT_LT(EnergyOf(sheep), before);
	CreateOrganism(Preset::Plant, Point(sheep));
	before = EnergyOf(sheep);
	world.Update();
	EXPECT_GT(EnergyOf(sheep), before);
	EnergyOf(sheep) = 100;
	registry.GetComponent<Reproduction>(sheep).interval = 0;
	world.Update();
	auto animals = registry.Select<Diet>();
	ASSERT_EQ(animals.size(), 2);
	for (auto animal : animals)
	{
		EXPECT_TRUE(registry.HasComponent<Mutated>(animal));
		EXPECT_FALSE(registry.HasComponent<Photosynthesis>(animal));
		EXPECT_EQ(registry.GetComponent<Diet>(animal).kind, Food::Plant);
	}
}

TEST_F(LifeTest, PoisonRequiresFeedingAndCanKill)
{
	auto wolf = CreateOrganism(Preset::Predator);
	auto sheep = CreateOrganism(Preset::Herbivore);
	Freeze(wolf);
	Freeze(sheep);
	registry.AddComponent(sheep, Mutated{});
	world.Update();
	EXPECT_FALSE(registry.HasComponent<Poisoning>(wolf));
	EnergyOf(wolf) = 1;
	EnergyOf(sheep) = 0.5;
	world.Update();
	for (int i = 0; i < 20; ++i)
	{
		world.Update();
	}
	ASSERT_TRUE(registry.HasComponent<Poisoning>(wolf));
	for (int i = 0; i < 3; ++i)
	{
		world.Update();
	}
	EXPECT_FALSE(registry.HasComponent<Energy>(wolf));
}

TEST_F(LifeTest, BothWolvesSharingMutatedSheepArePoisoned)
{
	auto first = CreateOrganism(Preset::Predator);
	auto second = CreateOrganism(Preset::Predator);
	auto sheep = CreateOrganism(Preset::Herbivore);
	for (auto entity : { first, second, sheep })
	{
		Freeze(entity);
	}
	registry.AddComponent(sheep, Mutated{});
	EnergyOf(first) = EnergyOf(second) = 50;
	EnergyOf(sheep) = 2;
	world.Update();
	EXPECT_DOUBLE_EQ(EnergyOf(first), 51.75);
	EXPECT_DOUBLE_EQ(EnergyOf(second), 50.25);
	for (int i = 0; i < 20; ++i)
	{
		world.Update();
	}
	EXPECT_TRUE(registry.HasComponent<Poisoning>(first));
	EXPECT_TRUE(registry.HasComponent<Poisoning>(second));
}

TEST_F(LifeTest, FinishingHealthySheepCuresAllParticipantsOnly)
{
	auto first = CreateOrganism(Preset::Predator);
	auto second = CreateOrganism(Preset::Predator);
	auto nearby = CreateOrganism(Preset::Predator);
	auto sheep = CreateOrganism(Preset::Herbivore);
	for (auto entity : { first, second, nearby, sheep })
	{
		Freeze(entity);
	}
	registry.AddComponent(first, Poisoning{});
	registry.AddComponent(second, PendingPoisoning{});
	registry.AddComponent(nearby, Poisoning{});
	Point(nearby) = { 80, 80 };
	EnergyOf(second) = 100;
	EnergyOf(sheep) = 3;
	world.Update();
	ASSERT_TRUE(registry.HasComponent<Poisoning>(first));
	ASSERT_TRUE(registry.HasComponent<Energy>(sheep));
	Point(first) = { 10, 10 };
	EnergyOf(second) = 50;
	world.Update();
	EXPECT_FALSE(registry.HasComponent<Energy>(sheep));
	EXPECT_FALSE(registry.HasComponent<Poisoning>(first));
	EXPECT_FALSE(registry.HasComponent<PendingPoisoning>(second));
	EXPECT_TRUE(registry.HasComponent<Poisoning>(nearby));
	for (int i = 0; i < 20; ++i)
	{
		world.Update();
	}
	EXPECT_FALSE(registry.HasComponent<Poisoning>(second));
}

TEST_F(LifeTest, EarlierBitesCountButNearbyWolvesStayHealthy)
{
	auto first = CreateOrganism(Preset::Predator);
	auto second = CreateOrganism(Preset::Predator);
	auto bystander = CreateOrganism(Preset::Predator);
	auto sheep = CreateOrganism(Preset::Herbivore);
	for (auto entity : { first, second, bystander, sheep })
	{
		Freeze(entity);
	}
	registry.AddComponent(sheep, Mutated{});
	EnergyOf(first) = 50;
	EnergyOf(second) = EnergyOf(bystander) = 100;
	EnergyOf(sheep) = 5;
	world.Update();
	world.Update();
	EXPECT_FALSE(registry.HasComponent<PendingPoisoning>(first));
	Point(first) = { 10, 10 };
	EnergyOf(second) = 50;
	world.Update();
	EXPECT_FALSE(registry.HasComponent<Energy>(sheep));
	for (int i = 0; i < 19; ++i)
	{
		world.Update();
	}
	EXPECT_FALSE(registry.HasComponent<Poisoning>(first));
	EXPECT_FALSE(registry.HasComponent<Poisoning>(second));
	world.Update();
	EXPECT_TRUE(registry.HasComponent<Poisoning>(first));
	EXPECT_TRUE(registry.HasComponent<Poisoning>(second));
	EXPECT_FALSE(registry.HasComponent<Poisoning>(bystander));
}

TEST_F(LifeTest, FullSheepDoesNotMutateFromProximity)
{
	auto plant = CreateOrganism(Preset::Plant);
	registry.AddComponent(plant, Mutated{});
	auto sheep = CreateOrganism(Preset::Herbivore);
	Freeze(sheep);
	EnergyOf(sheep) = 100;
	world.Update();
	EXPECT_FALSE(registry.HasComponent<Mutated>(sheep));
	EXPECT_FALSE(registry.HasComponent<FeedingHistory>(plant));
}

TEST_F(LifeTest, AllSheepThatAteMutatedPlantMutateWhenItIsGone)
{
	world = World(42, 0);
	auto plant = CreateOrganism(Preset::Plant);
	auto first = CreateOrganism(Preset::Herbivore);
	auto second = CreateOrganism(Preset::Herbivore);
	auto last = CreateOrganism(Preset::Herbivore);
	auto nearby = CreateOrganism(Preset::Herbivore);
	for (auto entity : { plant, first, second, last, nearby })
	{
		Freeze(entity);
	}
	registry.AddComponent(plant, Mutated{});
	EnergyOf(plant) = 2.5;
	EnergyOf(last) = EnergyOf(nearby) = 100;
	world.Update();
	EXPECT_FALSE(registry.HasComponent<Mutated>(first));
	EXPECT_FALSE(registry.HasComponent<Mutated>(second));
	Point(first) = { 10, 10 };
	Point(second) = { 90, 90 };
	EnergyOf(last) = 70;
	world.Update();
	EXPECT_FALSE(registry.HasComponent<Energy>(plant));
	for (auto sheep : { first, second, last })
	{
		EXPECT_TRUE(registry.HasComponent<Mutated>(sheep));
		EXPECT_FALSE(registry.HasComponent<Photosynthesis>(sheep));
	}
	EXPECT_FALSE(registry.HasComponent<Mutated>(nearby));
}

TEST_F(LifeTest, ConsumersShareLimitedEnergy)
{
	auto a = CreateOrganism(Preset::Herbivore);
	auto b = CreateOrganism(Preset::Herbivore);
	auto food = CreateOrganism(Preset::Plant);
	Freeze(a);
	Freeze(b);
	Freeze(food);
	EnergyOf(a) = 99.75;
	EnergyOf(b) = 65;
	EnergyOf(food) = 0.75;
	world.Update();
	EXPECT_EQ(EnergyOf(a), 100);
	EXPECT_EQ(EnergyOf(b), 65.5);
	EXPECT_FALSE(registry.HasComponent<Energy>(food));
}

TEST_F(LifeTest, PredatorsCannotEatPlantsOrEachOther)
{
	auto a = CreateOrganism(Preset::Predator);
	auto b = CreateOrganism(Preset::Predator);
	auto plant = CreateOrganism(Preset::Plant);
	Freeze(a);
	Freeze(b);
	Freeze(plant);
	EnergyOf(a) = EnergyOf(b) = 65;
	EnergyOf(plant) = 35;
	world.Update();
	EXPECT_EQ(EnergyOf(a), 65);
	EXPECT_EQ(EnergyOf(b), 65);
	EXPECT_EQ(EnergyOf(plant), 35);
	auto prey = CreateOrganism(Preset::Herbivore);
	Freeze(prey);
	EnergyOf(prey) = 65;
	world.Update();
	EXPECT_DOUBLE_EQ(EnergyOf(prey), 65 - 2 * 35 * DT + 18 * DT);
	EXPECT_DOUBLE_EQ(EnergyOf(plant), 35 - 18 * DT);
}

TEST_F(LifeTest, HungrySheepReachesDistantPlant)
{
	auto sheep = CreateOrganism(Preset::Herbivore, { 10, 50 });
	auto plant = CreateOrganism(Preset::Plant, { 130, 50 });
	Freeze(plant);
	registry.RemoveComponent<Reproduction>(plant);
	EnergyOf(sheep) = 40;
	registry.GetComponent<Metabolism>(sheep).rate = 1;
	registry.GetComponent<Motion>(sheep) = { 10, 0.15 };
	for (int i = 0; i < 240; ++i)
	{
		world.Update();
	}
	EXPECT_LT(EnergyOf(plant), 70);
	EXPECT_LE(Distance(Point(sheep), Point(plant)), 2);
}

TEST_F(LifeTest, HungryWolfIgnoresPlantsAndOtherWolvesDuringDistantSearch)
{
	auto wolf = CreateOrganism(Preset::Predator, { 180, 50 });
	EnergyOf(wolf) = 40;
	registry.GetComponent<Metabolism>(wolf).rate = 1;
	registry.GetComponent<Motion>(wolf) = { 18, 0.15 };
	Freeze(CreateOrganism(Preset::Plant, { 210, 50 }));
	Freeze(CreateOrganism(Preset::Predator, { 220, 50 }));
	auto sheep = CreateOrganism(Preset::Herbivore, { 50, 50 });
	Freeze(sheep);
	for (int i = 0; i < 150; ++i)
	{
		world.Update();
	}
	EXPECT_LT(EnergyOf(sheep), 70);
	EXPECT_LE(Distance(Point(wolf), Point(sheep)), 2.5);
}

TEST_F(LifeTest, EscapeOverridesFoodAndCombinesThreats)
{
	auto entity = CreateOrganism(Preset::Herbivore);
	CreateOrganism(Preset::Plant, { 45, 50 });
	CreateOrganism(Preset::Predator, { 46, 50 });
	world.Update();
	EXPECT_GT(Point(entity).x, 50);
	CreateOrganism(Preset::Predator, { 51, 46 });
	world.Update();
	EXPECT_GT(Point(entity).x, 50 + registry.GetComponent<Flee>(entity).speed * DT);
	EXPECT_GT(Point(entity).y, 50);
}

TEST_F(LifeTest, OppositeThreatsGiveNonzeroEscape)
{
	auto entity = CreateOrganism(Preset::Herbivore);
	CreateOrganism(Preset::Predator, { 45, 50 });
	CreateOrganism(Preset::Predator, { 55, 50 });
	world.Update();
	EXPECT_NEAR(Distance(Point(entity), { 50, 50 }), registry.GetComponent<Flee>(entity).speed * DT, 1e-9);
}

TEST_F(LifeTest, DivisionRequiresTimeAndEnergy)
{
	auto entity = CreateOrganism(Preset::Plant, { 0, 0 });
	Freeze(entity);
	auto& reproduction = registry.GetComponent<Reproduction>(entity);
	reproduction.interval = 2 * DT;
	reproduction.radius = 12;
	EnergyOf(entity) = 70;
	world.Update();
	EXPECT_EQ(registry.Select<>().size(), 1);
	EnergyOf(entity) = 60;
	world.Update();
	EXPECT_EQ(registry.Select<>().size(), 1);
	EnergyOf(entity) = 70;
	world.Update();
	EXPECT_FALSE(registry.HasComponent<Energy>(entity));
	ASSERT_EQ(registry.Select<>().size(), 2);
	for (auto child : registry.Select<>())
	{
		EXPECT_EQ(EnergyOf(child), 35);
		EXPECT_EQ(Clamp(Point(child)), Point(child));
		EXPECT_LE(Distance(Point(child), { 0, 0 }), 12);
	}
}

TEST_F(LifeTest, DistantPlantsDoNotLimitDivision)
{
	auto parent = CreateOrganism(Preset::Plant, { 50, 50 });
	registry.GetComponent<Reproduction>(parent).interval = 0;
	for (int i = 0; i < 300; ++i)
	{
		CreateOrganism(Preset::Plant, { 150, 50 });
	}
	world.Update();
	EXPECT_FALSE(registry.HasComponent<Energy>(parent));
	EXPECT_EQ(registry.Select<FoodSource>().size(), 302);
	auto children = registry.Select<Mutated>();
	ASSERT_EQ(children.size(), 2);
	EXPECT_GE(Distance(Point(children[0]), Point(children[1])), 14);
}

TEST_F(LifeTest, DensePopulationRequiresMoreSpaceForNewPlants)
{
	auto parent = CreateOrganism(Preset::Plant);
	auto& reproduction = registry.GetComponent<Reproduction>(parent);
	reproduction.interval = 0;
	reproduction.radius = 6;
	for (int i = 0; i < 179; ++i)
	{
		CreateOrganism(Preset::Plant, { 150, 50 });
	}
	world.Update();
	EXPECT_TRUE(registry.HasComponent<Energy>(parent));
	EXPECT_EQ(world.GetPopulationStats().plants, 180);
}

TEST_F(LifeTest, NearbyPlantAcrossCellBoundaryDefersDivision)
{
	auto parent = CreateOrganism(Preset::Plant, { 49, 50 });
	CreateOrganism(Preset::Plant, { 51, 50 });
	auto& reproduction = registry.GetComponent<Reproduction>(parent);
	reproduction.interval = 0;
	reproduction.radius = 5;
	EnergyOf(parent) = 100;
	world.Update();
	EXPECT_EQ(EnergyOf(parent), 100);
	EXPECT_EQ(registry.Select<>().size(), 2);
}

TEST_F(LifeTest, BothChildrenNeedSpace)
{
	auto parent = CreateOrganism(Preset::Plant);
	auto& reproduction = registry.GetComponent<Reproduction>(parent);
	reproduction.interval = 0;
	reproduction.radius = 3;
	EnergyOf(parent) = 100;
	world.Update();
	EXPECT_EQ(EnergyOf(parent), 100);
	EXPECT_EQ(registry.Select<>().size(), 1);
}

TEST_F(LifeTest, BirthMutatesOnlyChildAndEnablesMovement)
{
	auto entity = CreateOrganism(Preset::Plant);
	EnergyOf(entity) = 100;
	registry.AddComponent(entity, Reproduction{ Method::Birth, 30, DT, 20 });
	world.Update();
	ASSERT_EQ(registry.Select<>().size(), 2);
	ASSERT_EQ(registry.Select<Motion>().size(), 1);
	EXPECT_FALSE(registry.HasComponent<Motion>(entity));
	auto child = registry.Select<Motion>().front();
	EXPECT_TRUE(registry.HasComponent<Mutated>(child));
	EXPECT_FALSE(registry.HasComponent<Mutated>(entity));
	EXPECT_TRUE(registry.HasComponent<Photosynthesis>(child));
	EXPECT_TRUE(registry.HasComponent<Reproduction>(child));
	EXPECT_EQ(registry.GetComponent<FoodSource>(child).kind, Food::Plant);
	EXPECT_DOUBLE_EQ(EnergyOf(entity) + EnergyOf(child), 100);
	auto before = Point(child);
	world.Update();
	EXPECT_GT(Distance(before, Point(child)), 0);
}

TEST_F(LifeTest, PhotosyntheticSheepIsNotAPlant)
{
	auto sheep = CreateOrganism(Preset::Herbivore);
	registry.AddComponent(sheep, Photosynthesis{ 4 });
	registry.AddComponent(sheep, Mutated{});
	auto stats = world.GetPopulationStats();
	EXPECT_EQ(stats.total, 1);
	EXPECT_EQ(stats.herbivores, 1);
	EXPECT_EQ(stats.photosynthetic, 1);
	EXPECT_EQ(stats.plants, 0);
}

TEST(WorldTest, OffspringCanSpawnAcrossTheFieldForEveryPreset)
{
	for (auto preset : { Preset::Plant, Preset::Herbivore, Preset::Predator })
	{
		World world(42);
		auto& registry = world.GetRegistry();
		auto parent = world.CreateOrganism(preset, { 0, 0 });
		registry.GetComponent<Energy>(parent).current = 100;
		registry.GetComponent<Reproduction>(parent).interval = 0;
		registry.RemoveComponent<Motion>(parent);
		world.Update();
		ASSERT_EQ(registry.Select<Position>().size(), 2);
		bool distant = false;
		registry.Each<Position>([&](Entity entity, Position point) {
			EXPECT_EQ(point, Clamp(point));
			if (entity != parent && (point.x > WIDTH / 2 || point.y > HEIGHT / 2))
			{
				distant = true;
			}
		});
		EXPECT_TRUE(distant);
	}
}

TEST_F(LifeTest, AnimalBirthNearCornerStaysInsideRadius)
{
	for (auto preset : { Preset::Herbivore, Preset::Predator })
	{
		auto parent = CreateOrganism(preset, { WIDTH, HEIGHT });
		Freeze(parent);
		EnergyOf(parent) = 100;
		registry.GetComponent<Reproduction>(parent).interval = 0;
		registry.GetComponent<Reproduction>(parent).radius = 5;
		world.Update();
		auto ids = registry.Select<Position>();
		ASSERT_EQ(ids.size(), 2);
		auto child = ids.back();
		EXPECT_LT(Point(child).x, WIDTH);
		EXPECT_LT(Point(child).y, HEIGHT);
		EXPECT_LE(Distance(Point(child), Point(parent)), 5);
		registry.DestroyEntity(child);
		registry.DestroyEntity(parent);
	}
}

TEST(WorldTest, SeedControlsPlacementOfAllThreePresets)
{
	World first(42), second(43), replay(42);
	for (auto world : { &first, &second, &replay })
	{
		world->Populate(1, 1, 1);
	}
	ASSERT_EQ(first.GetRegistry().Select<Position>().size(), 3);
	first.GetRegistry().Each<Position>([&](Entity entity, Position point) {
		EXPECT_EQ(point, Clamp(point));
		EXPECT_EQ(point, replay.GetRegistry().GetComponent<Position>(entity));
		EXPECT_NE(point, second.GetRegistry().GetComponent<Position>(entity));
	});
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
	auto& first = a.GetRegistry();
	auto& second = b.GetRegistry();
	ASSERT_EQ(first.Select<>(), second.Select<>());
	for (auto entity : first.Select<>())
	{
		EXPECT_EQ(first.GetComponent<Position>(entity), second.GetComponent<Position>(entity));
		EXPECT_EQ(first.GetComponent<Energy>(entity).current, second.GetComponent<Energy>(entity).current);
		EXPECT_EQ(first.HasComponent<Motion>(entity), second.HasComponent<Motion>(entity));
	}
}
