//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_EVENTREPOSITORY_H
#define OOD_EVENTREPOSITORY_H

#include "../../Domain/Entity/Event.h"
#include "Domain/Repository/EventRepositoryInterface.h"

#include <map>

class EventRepository : public EventRepositoryInterface
{
public:
	Event GetById(int eventId) const override;
	void Add(const Event& event) override;
	void Save(const Event& event) override;
	std::vector<int> GetEventIds() const override;

private:
	std::map<int, Event> m_events;
};

#endif // OOD_EVENTREPOSITORY_H
