//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "BirthdayService.h"
#include "ParticipationService.h"
#include <utility>

BirthdayService::BirthdayService(const AccountDomainService& accountService, const BirthdayDomainService& birthdayService)
	: m_accountService(accountService)
	, m_birthdayService(birthdayService)
{
}

void BirthdayService::Create(const CreateBirthdayInput& input) const
{
	const auto account = m_accountService.Current();
	Birthday birthday(input.GetBirthdayId(), account.m_userId, input.GetBirthdayName());
	birthday.SetWishes(account.m_userId, input.GetWishes());
	m_birthdayService.Add(birthday);
}

void BirthdayService::Rename(const int id, std::string name) const
{
	const auto actor = m_accountService.Current();
	auto birthday = m_birthdayService.Require(id);
	birthday.Rename(actor.m_userId, std::move(name));
	m_birthdayService.Save(birthday);
}

void BirthdayService::SetWishes(const int id, std::vector<std::string> wishes) const
{
	const auto actor = m_accountService.Current();
	auto birthday = m_birthdayService.Require(id);
	birthday.SetWishes(actor.m_userId, std::move(wishes));
	m_birthdayService.Save(birthday);
}

void BirthdayService::CreateFor(int id, const std::string& login, const std::string& name) const
{
	const auto organizer = m_accountService.Current();
	const auto person = m_accountService.Resolve(login);
	Birthday party(id, organizer.m_userId, person.m_userId, name);
	m_birthdayService.Add(party);
	if (!party.IsOwner(organizer.m_userId))
	{
		m_accountService.Notify(person.m_userId, "Вас указали именинником: " + name);
	}
}

void BirthdayService::SetDate(int id, const std::string& date) const
{
	const auto actor = m_accountService.Current();
	auto birthday = m_birthdayService.Require(id);
	birthday.SetDate(actor.m_userId, date);
	m_birthdayService.Save(birthday);
}
