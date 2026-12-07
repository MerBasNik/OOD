//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Event.h"
#include <stdexcept>
#include <utility>

Event::Event(const int eventId, const int ownerId, std::string name)
	: m_eventId(eventId)
	, m_ownerId(ownerId)
	, m_name(std::move(name))
{
}

void Event::Rename(const int actorId, std::string name)
{
	RequireOwner(actorId);
	m_name = std::move(name);
}

void Event::SetWishes(const int actorId, std::vector<std::string> wishes)
{
	RequireOwner(actorId);
	m_wishes = std::move(wishes);
}

int Event::GetId() const
{
	return m_eventId;
}

int Event::GetOwnerId() const
{
	return m_ownerId;
}

bool Event::IsOwner(const int actorId) const
{
	return m_ownerId == actorId;
}

void Event::RequireOwner(const int actorId) const
{
	if (!IsOwner(actorId))
	{
		throw std::runtime_error("Управлять этим праздником может только именинник");
	}
}

std::string Event::GetName() const
{
	return m_name;
}

std::vector<std::string> Event::GetWishes() const
{
	return m_wishes;
}
