#ifndef OOD_LIFE_DIRECTION_H
#define OOD_LIFE_DIRECTION_H

#include "Components.h"

inline Velocity Direction(double x, double y, double speed)
{
	double length = std::hypot(x, y);
	if (length == 0)
	{
		return { speed, 0 };
	}
	return { speed * x / length, speed * y / length };
}
#endif
