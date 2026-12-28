//
// Created by Вадим Патрушев on 28.12.2026.
//

#include "Model/Registry.h"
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

TEST(RegistryTest, EachAllowsValueChangesAndNestedReadOnlyQueries)
{
	Registry registry;
	auto entity = registry.CreateEntity();
	registry.AddComponent(entity, 1);
	registry.AddComponent(entity, 2.);
	registry.Each<int, double>([&](Entity, int& value, double& scale) {
		value = 3;
		scale = 4;
		std::as_const(registry).Each<double, int>([&](Entity, auto& factor, auto& number) {
			static_assert(std::is_const_v<std::remove_reference_t<decltype(number)>>);
			static_assert(std::is_const_v<std::remove_reference_t<decltype(factor)>>);
			EXPECT_EQ(number * factor, 12);
		});
		EXPECT_THROW(registry.RemoveComponent<int>(entity), std::logic_error);
		EXPECT_THROW(registry.AddComponent(entity, 3.f), std::logic_error);
		EXPECT_THROW(registry.CreateEntity(), std::logic_error);
	});
	EXPECT_EQ(registry.GetComponent<int>(entity), 3);
}

TEST(RegistryTest, FailedMutationDoesNotLeaveRegistryLocked)
{
	Registry registry;
	auto entity = registry.CreateEntity();
	registry.AddComponent(entity, 1);
	EXPECT_THROW(registry.Each<int>([&](Entity id, int) { registry.DestroyEntity(id); }), std::logic_error);
	EXPECT_TRUE(registry.HasComponent<int>(entity));
	registry.DestroyEntity(entity);
	EXPECT_TRUE(registry.Select<>().empty());
}

TEST(RegistryTest, FailedCloneLeavesOnlyOriginalEntity)
{
	struct ThrowOnCopy
	{
		ThrowOnCopy() = default;
		ThrowOnCopy(ThrowOnCopy&&) = default;
		ThrowOnCopy& operator=(ThrowOnCopy&&) = default;
		ThrowOnCopy(const ThrowOnCopy&) { throw std::runtime_error("copy failed"); }
	};
	Registry registry;
	auto entity = registry.CreateEntity();
	registry.AddComponent(entity, ThrowOnCopy{});
	registry.AddComponent(entity, 1);
	EXPECT_THROW(registry.CloneEntity(entity), std::runtime_error);
	EXPECT_EQ(registry.Select<>(), std::vector<Entity>{ entity });
	EXPECT_EQ(registry.Select<int>(), std::vector<Entity>{ entity });
}
