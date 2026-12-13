//
// Created by Вадим Патрушев on 12.12.2026.
//

#include "Birthday.h"
#include <stdexcept>
#include <utility>
#include <chrono>
#include <algorithm>

Birthday::Birthday(const int eventId, const UserId ownerId, std::string name)
	: m_eventId(eventId)
	, m_ownerId(ownerId)
	, m_name(std::move(name))
{
}

void Birthday::Rename(const UserId actorId, std::string name)
{
	if (!IsOwner(actorId))
	{
		throw std::runtime_error("Изменить название может именинник");
	}
	m_name = std::move(name);
}

void Birthday::SetWishes(const UserId actorId, std::vector<std::string> wishes)
{
	RequireOwner(actorId);
	m_wishes = std::move(wishes);
}

int Birthday::GetId() const
{
	return m_eventId;
}

UserId Birthday::GetOwnerId() const
{
	return m_ownerId;
}

bool Birthday::IsOwner(const UserId actorId) const
{
	return m_ownerId == actorId;
}

void Birthday::RequireOwner(const UserId actorId) const
{
	if (!IsOwner(actorId))
	{
		throw std::runtime_error("Управлять этим праздником может только именинник");
	}
}

std::string Birthday::GetName() const
{
	return m_name;
}

std::vector<std::string> Birthday::GetWishes() const
{
	return m_wishes;
}

void Birthday::SetDate(const UserId user, const std::string& date)
{
	if (!IsOwner(user))
	{
		throw std::runtime_error("Дату меняет именинник");
	}
	m_date = date;
}

const std::string& Birthday::GetDate() const
{
	return m_date;
}
