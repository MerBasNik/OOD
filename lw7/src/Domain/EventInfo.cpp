//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "EventInfo.h"
#include <stdexcept>

EventInfo::EventInfo(const int id, const int celebrant)
	: m_eventId(id)
	, m_userId(celebrant)
{
}

int EventInfo::GetId() const
{
	return m_eventId;
}

bool EventInfo::IsOwner(const int actor) const
{
	return actor == m_userId;
}

void EventInfo::RequireOwner(const int actor) const
{
	if (!IsOwner(actor))
	{
		throw std::runtime_error("Управлять этим праздником может только именинник");
	}
}
