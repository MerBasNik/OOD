//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_EVENTSERVICE_H
#define OOD_EVENTSERVICE_H

#include "../../Domain/Repository/EventRepositoryInterface.h"
#include "../../Domain/Repository/SessionReadRepositoryInterface.h"
#include "App/Input/CreateEventInput.h"
#include "Domain/Entity/Birthday.h"
#include "Domain/Repository/AccountRepositoryInterface.h"
#include <string>

class EventService
{
public:
	EventService(const SessionReadRepositoryInterface& session, EventRepositoryInterface& eventRepository, AccountRepositoryInterface& accounts);
	void Create(const CreateEventInput& input) const;
	void CreateFor(int id, const std::string& login, const std::string& name) const;
	void SetDate(int id, const std::string& date) const;
	void Rename(int id, std::string name) const;
	void SetWishes(int id, std::vector<std::string> wishes) const;

private:
	const SessionReadRepositoryInterface& m_session;
	EventRepositoryInterface& m_eventRepository;
	AccountRepositoryInterface& m_accounts;

	void VerifyAdding(bool isAdd) const;
	Account VerifyAccount(const std::optional<Account> &account) const;
	Birthday VerifyEvent(const std::optional<Birthday> &event) const;
};

#endif // OOD_EVENTSERVICE_H
