//
// Created by Вадим Патрушев on 27.12.2026.
//

#include "../Components/Energy.h"
#include "../Components/Metabolism.h"
#include "../Components/PendingPoisoning.h"
#include "../Components/Photosynthesis.h"
#include "../Components/Poisoning.h"
#include "Systems.h"

void UpdateEnergy(Registry& registry)
{
	registry.Each<Photosynthesis, Energy>([](Entity, const Photosynthesis& photo, Energy& energy) {
		energy.current = std::min(energy.maximum, energy.current + photo.rate * DT);
	});
	registry.Each<Metabolism, Energy>([](Entity, const Metabolism& metabolism, Energy& energy) {
		energy.current = std::max(0., energy.current - metabolism.rate * DT);
	});
	std::vector<Entity> recovered;
	registry.Each<Poisoning, Energy>([&](Entity entity, Poisoning& poison, Energy& energy) {
		double duration = std::min(DT, poison.secondsRemaining);
		energy.current = std::max(0., energy.current - duration * poison.damagePerSecond);
		poison.secondsRemaining -= duration;
		if (poison.secondsRemaining < 1e-9)
		{
			recovered.push_back(entity);
		}
	});
	for (auto entity : recovered)
	{
		registry.RemoveComponent<Poisoning>(entity);
	}

	// Сначала проходит полная секунда без урона. Первый расход энергии — на следующем шаге.
	std::vector<Entity> activated;
	registry.Each<PendingPoisoning>([&](Entity entity, PendingPoisoning& pending) {
		pending.secondsRemaining -= DT;
		if (pending.secondsRemaining < 1e-9)
		{
			activated.push_back(entity);
		}
	});
	for (auto entity : activated)
	{
		registry.RemoveComponent<PendingPoisoning>(entity);
		registry.AddComponent(entity, Poisoning{});
	}
}

void UpdateLifetime(Registry& registry)
{
	std::vector<Entity> dead;
	registry.Each<Energy>([&](Entity entity, const Energy& energy) {
		if (energy.current <= 0)
		{
			dead.push_back(entity);
		}
	});
	for (auto entity : dead)
	{
		registry.DestroyEntity(entity);
	}
}
