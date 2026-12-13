//
// Created by Вадим Патрушев on 12.12.2026.
//

#include "Birthday.h"
#include <stdexcept>
#include <utility>
#include <chrono>
#include <algorithm>

Birthday::Birthday(const int birthdayId, const UserId ownerId, std::string name)
	: Birthday(birthdayId, ownerId, ownerId, std::move(name))
{
}

Birthday::Birthday(const int birthdayId, const UserId organizer, const UserId ownerId, std::string name)
	: m_birthdayId(birthdayId)
	, m_organizer(organizer)
	, m_ownerId(ownerId)
	, m_name(std::move(name))
{
}

void Birthday::Rename(const UserId actorId, std::string name)
{
	if (!CanManage(actorId))
	{
		throw std::runtime_error("Изменить название может организатор или именинник");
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
	return m_birthdayId;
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
	if (!CanManage(user))
	{
		throw std::runtime_error("Дату меняет организатор или именинник");
	}
	m_date = date;
}

const std::string& Birthday::GetDate() const
{
	return m_date;
}

UserId Birthday::GetOrganizerId() const
{
	return m_organizer;
}

bool Birthday::CanManage(UserId user) const
{
	return IsOwner(user) || user == m_organizer;
}

