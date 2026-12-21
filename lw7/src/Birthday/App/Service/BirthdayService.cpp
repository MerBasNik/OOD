//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Birthday/App/Service/BirthdayService.h"
#include "Participation/App/Service/ParticipationService.h"
#include <utility>

BirthdayService::BirthdayService(
	const UserAppService& userAppService,
	const AuthorizeAppService& authorizeAppService,
	const BirthdayDomainService& birthdayService,
	InboxAppService& inboxService
)
	: m_userAppService(userAppService)
	, m_authorizeAppService(authorizeAppService)
	, m_birthdayService(birthdayService)
	, m_inboxService(inboxService)
{
}

void BirthdayService::Create(const CreateBirthdayInput& input) const
{
	const auto user = m_authorizeAppService.GetCurrent();
	Birthday birthday(user.m_userId, input.GetBirthdayName());
	birthday.SetWishes(user.m_userId, input.GetWishes());
	m_birthdayService.Add(birthday);
}

void BirthdayService::Rename(const int id, std::string name) const
{
	const auto user = m_authorizeAppService.GetCurrent();
	auto birthday = m_birthdayService.Require(id);
	birthday.Rename(user.m_userId, std::move(name));
	m_birthdayService.Save(birthday);
}

void BirthdayService::SetWishes(const int id, std::vector<std::string> wishes) const
{
	const auto user = m_authorizeAppService.GetCurrent();
	auto birthday = m_birthdayService.Require(id);
	birthday.SetWishes(user.m_userId, std::move(wishes));
	m_birthdayService.Save(birthday);
}

void BirthdayService::AddWish(const int id, std::string wish) const
{
	const auto user = m_authorizeAppService.GetCurrent();
	auto birthday = m_birthdayService.Require(id);
	birthday.AddWish(user.m_userId, std::move(wish));
	m_birthdayService.Save(birthday);
}

void BirthdayService::RemoveWish(const int id, const int number) const
{
	const auto user = m_authorizeAppService.GetCurrent();
	auto birthday = m_birthdayService.Require(id);
	birthday.RemoveWish(user.m_userId, number);
	m_birthdayService.Save(birthday);
}

void BirthdayService::CreateFor(const std::string& login, const std::string& name) const
{
	const auto organizer = m_authorizeAppService.GetCurrent();
	const auto birthdayBoy = m_userAppService.Resolve(login);
	Birthday birthday(organizer.m_userId, birthdayBoy.m_userId, name);
	m_birthdayService.Add(birthday);
	if (!birthday.IsBirthdayBoy(organizer.m_userId))
	{
		m_inboxService.Notify(birthdayBoy.m_userId, "Вас указали именинником: " + name);
	}
}

void BirthdayService::SetDate(int id, const std::string& date) const
{
	const auto user = m_authorizeAppService.GetCurrent();
	auto birthday = m_birthdayService.Require(id);
	birthday.SetDate(user.m_userId, date);
	m_birthdayService.Save(birthday);
}
