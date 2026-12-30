//
// Created by Вадим Патрушев on 28.12.2026.
//

#ifndef OOD_LIFE_POSITION_H
#define OOD_LIFE_POSITION_H

#include "../WorldConstants.h"
#include <algorithm>
#include <cmath>

struct Position
{
	double x;
	double y;
	bool operator==(const Position&) const = default;
};

inline Position Clamp(const Position p)
{
	return { std::clamp(p.x, 0., WIDTH), std::clamp(p.y, 0., HEIGHT) };
}

inline double Distance(const Position a, const Position b)
{
	return std::hypot(a.x - b.x, a.y - b.y);
}

#endif
