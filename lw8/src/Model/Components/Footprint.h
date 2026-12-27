//
// Created by Вадим Патрушев on 28.12.2026.
//

#ifndef OOD_LIFE_FOOTPRINT_H
#define OOD_LIFE_FOOTPRINT_H

#include "Position.h"

struct Footprint
{
	Position position{};
	double angle = 0;
	double remaining = 0;
};

#endif
