//
// Created by Вадим Патрушев on 30.12.2026.
//

#ifndef OOD_LIFE_DEBUG_LAYERS_H
#define OOD_LIFE_DEBUG_LAYERS_H

#include "Model/Components.h"
#include "Model/Registry.h"

struct DebugLayers
{
	bool grid = false;
	bool radiusEat = false;
	bool reach = false;
	bool danger = false;

	enum class Radius
	{
		RadiusEat,
		Reach,
		Danger
	};

	void VisitRadii(const Registry& registry, auto draw) const
	{
		if (radiusEat || reach)
		{
			registry.Each<Position, Diet>([&](Entity, Position p, const Diet& diet) {
				if (radiusEat)
				{
					draw(p, diet.radius, Radius::RadiusEat);
				}
				if (reach)
				{
					draw(p, diet.radiusEat, Radius::Reach);
				}
			});
		}
		if (danger)
		{
			registry.Each<Position, Flee>([&](Entity, Position p, const Flee& flee) {
				draw(p, flee.radius, Radius::Danger);
			});
		}
	}
};

#endif
