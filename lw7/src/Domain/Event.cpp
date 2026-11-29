//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Event.h"
#include <utility>

Event::Event(const EventInfo info, std::string name)
	: m_info(info)
	, m_name(std::move(name))
{
}

void Event::Rename(const int actor, std::string name)
{
	m_info.RequireOwner(actor);
	m_name = std::move(name);
}

void Event::SetWishes(const int actor, std::vector<std::string> wishes)
{
	m_info.RequireOwner(actor);
	m_wishes = std::move(wishes);
}

EventInfo Event::GetInfo() const
{
	return m_info;
}

std::string Event::GetName() const
{
	return m_name;
}

std::vector<std::string> Event::GetWishes() const
{
	return m_wishes;
}
