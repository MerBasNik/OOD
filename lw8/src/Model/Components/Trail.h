//
// Created by Вадим Патрушев on 28.12.2026.
//

#ifndef OOD_LIFE_TRAIL_H
#define OOD_LIFE_TRAIL_H

#include "Footprint.h"
#include <array>

struct Trail
{
	static constexpr double lifetime = 1.2;
	static constexpr unsigned CAPACITY = 6;
	std::array<Footprint, CAPACITY> prints{};
	unsigned next = 0;
	double distance = 0;
};

#endif
