//
// Created by Вадим Патрушев on 28.12.2026.
//

#ifndef OOD_LIFE_REPRODUCTION_H
#define OOD_LIFE_REPRODUCTION_H

#include "../WorldConstants.h"
#include "Method.h"
#include <cmath>

struct Reproduction
{
	Method method;
	double threshold;
	double interval;
	double radius = std::hypot(WIDTH, HEIGHT);
	double elapsed = 0;
};

#endif
