//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "EventService.h"
#include "ParticipationService.h"
#include <stdexcept>
#include <utility>

EventService::EventService(const SessionReadRepositoryInterface& session, EventRepositoryInterface& eventRepository, AccountRepositoryInterface& accounts)
	: m_session(session)
	, m_eventRepository(eventRepository)
	, m_accounts(accounts)
{
}

void EventService::Create(const CreateEventInput& input) const
{
	const auto accountOpt = m_session.GetCurrent();
	const auto account = VerifyAccount(accountOpt);
	Birthday event(input.GetEventId(), account.m_userId, input.GetEventName());
	event.SetWishes(account.m_userId, input.GetWishes());
	auto isAdd = m_eventRepository.Add(event);
	VerifyAdding(isAdd);
}

void EventService::Rename(const int id, std::string name) const
{
	const auto actorOpt = m_session.GetCurrent();
	const auto actor = VerifyAccount(actorOpt);
	auto birthdayOpt = m_eventRepository.GetById(id);
	auto birthday = VerifyEvent(birthdayOpt);
	birthday.Rename(actor.m_userId, std::move(name));
	m_eventRepository.Save(birthday);
}

void EventService::SetWishes(const int id, std::vector<std::string> wishes) const
{
	const auto actorOpt = m_session.GetCurrent();
	const auto actor = VerifyAccount(actorOpt);
	auto birthdayOpt = m_eventRepository.GetById(id);
	auto birthday = VerifyEvent(birthdayOpt);
	birthday.SetWishes(actor.m_userId, std::move(wishes));
	m_eventRepository.Save(birthday);
}

void EventService::CreateFor(int id, const std::string& login, const std::string& name) const
{
	const auto organizerOpt = m_session.GetCurrent();
	const auto organizer = VerifyAccount(organizerOpt);
	const auto person = m_accounts.Find(login);
	if (!person)
	{
		throw std::runtime_error("Аккаунт именинника не найден");
	}
	Birthday party(id, organizer.m_userId, person->m_userId, name);
	auto isAdd = m_eventRepository.Add(party);
	VerifyAdding(isAdd);
	if (!party.IsOwner(organizer.m_userId))
	{
		m_accounts.Notify(person->m_userId, "Вас указали именинником: " + name);
	}
}

void EventService::SetDate(int id, const std::string& date) const
{
	const auto actorOpt = m_session.GetCurrent();
	const auto actor = VerifyAccount(actorOpt);
	auto birthdayOpt = m_eventRepository.GetById(id);
	auto birthday = VerifyEvent(birthdayOpt);
	birthday.SetDate(actor.m_userId, date);
	m_eventRepository.Save(birthday);
}

void EventService::VerifyAdding(const bool isAdd) const
{
	if (!isAdd)
	{
		throw std::runtime_error("Праздник с таким номером уже существует");
	}
}

Account EventService::VerifyAccount(const std::optional<Account> &account) const
{
	if (!account)
	{
		throw std::runtime_error("Сначала войдите в аккаунт");
	}
	return *account;
}

Birthday EventService::VerifyEvent(const std::optional<Birthday> &event) const
{
	if (!event)
	{
		throw std::runtime_error("Праздник с таким номером не найден");
	}
	return *event;
}
