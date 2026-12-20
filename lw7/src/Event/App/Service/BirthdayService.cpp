//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Event/App/Service/BirthdayService.h"
#include "Participation/App/Service/ParticipationService.h"
#include <utility>

BirthdayService::BirthdayService(
	const AccountService& accountService,
	const BirthdayDomainService& birthdayService,
	InboxAppService& inboxService
)
	: m_accountService(accountService)
	, m_birthdayService(birthdayService)
	, m_inboxService(inboxService)
{
}

void BirthdayService::Create(const CreateBirthdayInput& input) const
{
	const auto user = m_accountService.GetCurrent();
	Birthday birthday(user.m_userId, input.GetBirthdayName());
	birthday.SetWishes(user.m_userId, input.GetWishes());
	m_birthdayService.Add(birthday);
}

void BirthdayService::Rename(const int id, std::string name) const
{
	const auto user = m_accountService.GetCurrent();
	auto birthday = m_birthdayService.Require(id);
	birthday.Rename(user.m_userId, std::move(name));
	m_birthdayService.Save(birthday);
}

void BirthdayService::SetWishes(const int id, std::vector<std::string> wishes) const
{
	const auto user = m_accountService.GetCurrent();
	auto birthday = m_birthdayService.Require(id);
	birthday.SetWishes(user.m_userId, std::move(wishes));
	m_birthdayService.Save(birthday);
}

void BirthdayService::CreateFor(const std::string& login, const std::string& name) const
{
	const auto organizer = m_accountService.GetCurrent();
	const auto birthdayBoy = m_accountService.Resolve(login);
	Birthday birthday(organizer.m_userId, birthdayBoy.m_userId, name);
	m_birthdayService.Add(birthday);
	if (!birthday.IsBirthdayBoy(organizer.m_userId))
	{
		m_inboxService.Notify(birthdayBoy.m_userId, "Вас указали именинником: " + name);
	}
}

void BirthdayService::SetDate(int id, const std::string& date) const
{
	const auto user = m_accountService.GetCurrent();
	auto birthday = m_birthdayService.Require(id);
	birthday.SetDate(user.m_userId, date);
	m_birthdayService.Save(birthday);
}
