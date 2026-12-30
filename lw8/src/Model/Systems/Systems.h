//
// Created by Вадим Патрушев on 27.12.2026.
//

#ifndef OOD_LIFE_SYSTEMS_H
#define OOD_LIFE_SYSTEMS_H

#include "../Grid.h"
#include <random>

void UpdateEnergy(Registry& registry);
void UpdateLifetime(Registry& registry);
void UpdateVelocity(Registry& registry, const Grid& grid, std::mt19937& random);
void UpdateMovement(Registry& registry);
void UpdateFeeding(Registry& registry, const Grid& grid);
void UpdateReproduction(Registry& registry, Grid& grid, std::mt19937& random, double mutationChance);

#endif
