//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_EVENTREPOSITORY_H
#define OOD_EVENTREPOSITORY_H

#include "../Domain/Event.h"
#include <map>

class EventRepository
{
public:
	Event Load(int id) const;
	EventInfo GetEventInfo(int id) const;
	void Add(const Event& event);
	void Save(const Event& event);
	std::vector<int> GetIds() const;

private:
	const Event& Get(int id) const;

	std::map<int, Event> m_events;
};

#endif // OOD_EVENTREPOSITORY_H
