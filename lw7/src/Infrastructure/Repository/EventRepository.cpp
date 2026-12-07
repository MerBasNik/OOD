//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "./EventRepository.h"
#include "Domain/Entity/Event.h"

Event EventRepository::GetById(const int eventId) const
{
	auto found = m_events.find(eventId);
	if (found == m_events.end())
	{
		throw std::runtime_error("Праздник с таким номером не найден");
	}
	return found->second;
}

void EventRepository::Add(const Event& event)
{
	const auto result = m_events.insert({ event.GetId(), event });
	if (!result.second)
	{
		throw std::runtime_error("Праздник с таким номером уже существует");
	}
}

void EventRepository::Save(const Event& event)
{
	const int eventId = event.GetId();
	auto found = m_events.find(eventId);
	if (found == m_events.end())
	{
		m_events.insert({ eventId, event });
	}
	else
	{
		found->second = event;
	}
}

std::vector<Event> EventRepository::GetAll() const
{
	std::vector<Event> events;
	events.reserve(m_events.size());
	for (const auto& entry : m_events)
	{
		events.push_back(entry.second);
	}
	return events;
}
