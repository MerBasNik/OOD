//
// Created by Вадим Патрушев on 27.12.2026.
//

#ifndef OOD_LIFE_DIRECTION_H
#define OOD_LIFE_DIRECTION_H

#include "Components/Velocity.h"
#include <cmath>

inline Velocity Direction(const double x, const double y, const double speed)
{
	const double length = std::hypot(x, y);
	if (length == 0)
	{
		return { speed, 0 };
	}
	return { speed * x / length, speed * y / length };
}
#endif
