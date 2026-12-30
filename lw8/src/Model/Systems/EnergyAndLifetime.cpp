//
// Created by Вадим Патрушев on 27.12.2026.
//

#include "../Components/Energy.h"
#include "../Components/Metabolism.h"
#include "../Components/PendingPoisoning.h"
#include "../Components/Photosynthesis.h"
#include "../Components/Poisoning.h"
#include "Poison.h"
#include "Systems.h"

static void ApplyPoisonDamage(Registry& registry)
{
	std::vector<Entity> recovered;
	registry.Each<Poisoning, Energy>([&](const Entity entity, Poisoning& poison, Energy& energy) {
		double duration = std::min(DT, poison.secondsRemaining);
		const double vulnerability = PoisonVulnerability(registry, entity);
		energy.current = std::max(0., energy.current - duration * poison.damagePerSecond * vulnerability);
		poison.secondsRemaining -= duration;
		if (poison.secondsRemaining < TIME_TOLERANCE || vulnerability == 0)
		{
			recovered.push_back(entity);
		}
	});
	for (const auto entity : recovered)
	{
		registry.RemoveComponent<Poisoning>(entity);
	}
}

static void ActivatePendingPoisoning(Registry& registry)
{
	std::vector<Entity> activated;
	registry.Each<PendingPoisoning>([&](const Entity entity, PendingPoisoning& pending) {
		pending.secondsRemaining -= DT;
		if (pending.secondsRemaining < TIME_TOLERANCE)
		{
			activated.push_back(entity);
		}
	});
	for (const auto entity : activated)
	{
		registry.RemoveComponent<PendingPoisoning>(entity);
		registry.AddComponent(entity, Poisoning{});
	}
}

void UpdateEnergy(Registry& registry)
{
	registry.Each<Photosynthesis, Energy>([](Entity, const Photosynthesis& photo, Energy& energy) {
		energy.current = std::min(energy.maximum, energy.current + photo.rate * DT);
	});
	registry.Each<Metabolism, Energy>([](Entity, const Metabolism& metabolism, Energy& energy) {
		energy.current = std::max(0., energy.current - metabolism.rate * DT);
	});
	ApplyPoisonDamage(registry);
	ActivatePendingPoisoning(registry);
}

void UpdateLifetime(Registry& registry)
{
	std::vector<Entity> dead;
	registry.Each<Energy>([&](const Entity entity, const Energy& energy) {
		if (energy.current <= 0)
		{
			dead.push_back(entity);
		}
	});
	for (const auto entity : dead)
	{
		registry.DestroyEntity(entity);
	}
}
