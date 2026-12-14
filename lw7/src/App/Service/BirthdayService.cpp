//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "BirthdayService.h"
#include "ParticipationService.h"
#include <utility>

BirthdayService::BirthdayService(const UserService& userService, const BirthdayDomainService& birthdayService)
	: m_userService(userService)
	, m_birthdayService(birthdayService)
{
}

void BirthdayService::Create(const CreateBirthdayInput& input) const
{
	const auto user = m_userService.Current();
	Birthday birthday(input.GetBirthdayId(), user.m_userId, input.GetBirthdayName());
	birthday.SetWishes(user.m_userId, input.GetWishes());
	m_birthdayService.Add(birthday);
}

void BirthdayService::Rename(const int id, std::string name) const
{
	const auto user = m_userService.Current();
	auto birthday = m_birthdayService.Require(id);
	birthday.Rename(user.m_userId, std::move(name));
	m_birthdayService.Save(birthday);
}

void BirthdayService::SetWishes(const int id, std::vector<std::string> wishes) const
{
	const auto user = m_userService.Current();
	auto birthday = m_birthdayService.Require(id);
	birthday.SetWishes(user.m_userId, std::move(wishes));
	m_birthdayService.Save(birthday);
}

void BirthdayService::CreateFor(const int id, const std::string& login, const std::string& name) const
{
	const auto organizer = m_userService.Current();
	const auto owner = m_userService.Resolve(login);
	Birthday birthday(id, organizer.m_userId, owner.m_userId, name);
	m_birthdayService.Add(birthday);
	if (!birthday.IsOwner(organizer.m_userId))
	{
		m_userService.Notify(owner.m_userId, "Вас указали именинником: " + name);
	}
}

void BirthdayService::SetDate(int id, const std::string& date) const
{
	const auto user = m_userService.Current();
	auto birthday = m_birthdayService.Require(id);
	birthday.SetDate(user.m_userId, date);
	m_birthdayService.Save(birthday);
}
