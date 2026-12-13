//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "EventService.h"
#include "ParticipationService.h"
#include <utility>

EventService::EventService(const AccountDomainService& accountService, const BirthdayDomainService& birthdayService)
	: m_accountService(accountService)
	, m_birthdayService(birthdayService)
{
}

void EventService::Create(const CreateEventInput& input) const
{
	const auto account = m_accountService.Current();
	Birthday event(input.GetEventId(), account.m_userId, input.GetEventName());
	event.SetWishes(account.m_userId, input.GetWishes());
	m_birthdayService.Add(event);
}

void EventService::Rename(const int id, std::string name) const
{
	const auto actor = m_accountService.Current();
	auto birthday = m_birthdayService.Require(id);
	birthday.Rename(actor.m_userId, std::move(name));
	m_birthdayService.Save(birthday);
}

void EventService::SetWishes(const int id, std::vector<std::string> wishes) const
{
	const auto actor = m_accountService.Current();
	auto birthday = m_birthdayService.Require(id);
	birthday.SetWishes(actor.m_userId, std::move(wishes));
	m_birthdayService.Save(birthday);
}

void EventService::CreateFor(int id, const std::string& login, const std::string& name) const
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

void EventService::SetDate(int id, const std::string& date) const
{
	const auto actor = m_accountService.Current();
	auto birthday = m_birthdayService.Require(id);
	birthday.SetDate(actor.m_userId, date);
	m_birthdayService.Save(birthday);
}
