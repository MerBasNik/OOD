//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "EventRepository.h"
#include <stdexcept>

const Event& EventRepository::Get(const int id) const
{
	auto found = m_events.find(id);
	if (found == m_events.end())
	{
		throw std::runtime_error("Праздник с таким номером не найден");
	}
	return found->second;
}

Event EventRepository::Load(const int id) const
{
	return Get(id);
}

EventInfo EventRepository::GetEventInfo(const int id) const
{
	return Get(id).GetInfo();
}

void EventRepository::Add(const Event& event)
{
	const auto result = m_events.insert({ event.GetInfo().GetId(), event });
	if (!result.second)
	{
		throw std::runtime_error("Праздник с таким номером уже существует");
	}
}

void EventRepository::Save(const Event& event)
{
	const int id = event.GetInfo().GetId();
	auto found = m_events.find(id);
	if (found == m_events.end())
	{
		m_events.insert({ id, event });
	}
	else
	{
		found->second = event;
	}
}

std::vector<int> EventRepository::GetIds() const
{
	std::vector<int> ids;
	ids.reserve(m_events.size());
	for (const auto& entry : m_events)
	{
		ids.push_back(entry.first);
	}
	return ids;
}
