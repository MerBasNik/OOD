//
// Created by Вадим Патрушев on 28.12.2026.
//

#ifndef OOD_LIFE_FEEDING_HISTORY_H
#define OOD_LIFE_FEEDING_HISTORY_H

#include "../Registry.h"
#include <set>

struct FeedingHistory
{
	std::set<Entity> consumers;
};

#endif
