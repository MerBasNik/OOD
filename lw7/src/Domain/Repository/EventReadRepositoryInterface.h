//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_EVENTREADREPOSITORYINTERFACE_H
#define OOD_EVENTREADREPOSITORYINTERFACE_H

#include "../../Domain/Entity/Event.h"
#include <vector>

class EventReadRepositoryInterface
{
public:
	virtual ~EventReadRepositoryInterface() = default;
	virtual Event GetById(int eventId) const = 0;
	virtual std::vector<int> GetEventIds() const = 0;
};

#endif // OOD_EVENTREADREPOSITORYINTERFACE_H
