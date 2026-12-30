//
// Created by Вадим Патрушев on 30.12.2026.
//

#ifndef OOD_LIFE_POISON_H
#define OOD_LIFE_POISON_H

#include "../Components/PoisonResistance.h"
#include "../Registry.h"
#include <algorithm>

inline double PoisonVulnerability(const Registry& registry, const Entity entity)
{
	const auto* resistance = registry.FindComponent<PoisonResistance>(entity);
	return resistance ? 1 - std::clamp(resistance->fraction, 0., 1.) : 1;
}

#endif
