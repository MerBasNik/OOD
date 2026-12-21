//
// Created by Вадим Патрушев on 12.12.2026.
//

#include "Birthday/Domain/Entity/Birthday.h"
#include <algorithm>
#include <chrono>
#include <stdexcept>
#include <utility>

Birthday::Birthday(const UserId birthdayBoyId, std::string name)
	: Birthday(birthdayBoyId, birthdayBoyId, std::move(name))
{
}

Birthday::Birthday(const UserId organizer, const UserId birthdayBoyId, std::string name)
	: m_birthdayId(++m_birthdayCount)
	, m_organizerId(organizer)
	, m_birthdayBoyId(birthdayBoyId)
	, m_name(std::move(name))
{
}

void Birthday::Rename(const UserId userId, std::string name)
{
	if (!CanManage(userId))
	{
		throw std::runtime_error("Изменить название может организатор или именинник");
	}
	m_name = std::move(name);
}

void Birthday::SetWishes(const UserId userId, std::vector<std::string> wishes)
{
	RequireBirthdayBoy(userId);
	m_wishes = std::move(wishes);
}

void Birthday::AddWish(const UserId userId, std::string wish)
{
	RequireBirthdayBoy(userId);
	if (wish.empty())
	{
		throw std::invalid_argument("Введите текст пожелания");
	}
	m_wishes.push_back(std::move(wish));
}

void Birthday::RemoveWish(const UserId userId, const int number)
{
	RequireBirthdayBoy(userId);
	if (number < 1 || m_wishes.size() < number)
	{
		throw std::out_of_range("Пожелания с таким номером нет");
	}
	m_wishes.erase(m_wishes.begin() + (number - 1));
}

int Birthday::GetId() const
{
	return m_birthdayId;
}

UserId Birthday::GetBirthdayBoyId() const
{
	return m_birthdayBoyId;
}

bool Birthday::IsBirthdayBoy(const UserId userId) const
{
	return m_birthdayBoyId == userId;
}

void Birthday::RequireBirthdayBoy(const UserId userId) const
{
	if (!IsBirthdayBoy(userId))
	{
		throw std::runtime_error("Изменять пожелания может только именинник");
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
	return m_organizerId;
}

bool Birthday::CanManage(const UserId user) const
{
	return IsBirthdayBoy(user) || user == m_organizerId;
}
