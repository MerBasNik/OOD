//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "./EventRepository.h"
#include "Domain/Entity/Birthday.h"

std::optional<Birthday> EventRepository::GetById(const int eventId) const
{
	auto found = m_events.find(eventId);
	if (found == m_events.end())
	{
		return std::nullopt;
	}
	return found->second;
}

bool EventRepository::Add(const Birthday& event)
{
	const auto result = m_events.insert({ event.GetId(), event });
	if (!result.second)
	{
		return false;
	}
	return true;
}

void EventRepository::Save(const Birthday& event)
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

std::vector<Birthday> EventRepository::GetAll() const
{
	std::vector<Birthday> events;
	events.reserve(m_events.size());
	for (const auto& entry : m_events)
	{
		events.push_back(entry.second);
	}
	return events;
}
