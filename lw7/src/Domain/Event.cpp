//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Event.h"
#include <stdexcept>
#include <utility>

Event::Event(int id, int ownerId, std::string name)
	: m_id(id)
	, m_ownerId(ownerId)
	, m_name(std::move(name))
{
}

void Event::Rename(const int actor, std::string name)
{
	RequireOwner(actor);
	m_name = std::move(name);
}

void Event::SetWishes(const int actor, std::vector<std::string> wishes)
{
	RequireOwner(actor);
	m_wishes = std::move(wishes);
}

int Event::GetId() const
{
	return m_id;
}

int Event::GetOwnerId() const
{
	return m_ownerId;
}

bool Event::IsOwner(int actor) const
{
	return m_ownerId == actor;
}

void Event::RequireOwner(int actor) const
{
	if (!IsOwner(actor))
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
