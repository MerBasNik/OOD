//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_PARTICIPATIONSERVICE_H
#define OOD_PARTICIPATIONSERVICE_H

#include "../../Domain/Entity/Participation.h"
#include "../../Domain/Repository/EventReadRepositoryInterface.h"
#include "../../Domain/Repository/ParticipationRepositoryInterface.h"
#include "../../Domain/Repository/SessionReadRepositoryInterface.h"
#include "Domain/Entity/Birthday.h"

#include <string>
#include "Domain/Repository/AccountRepositoryInterface.h"

class ParticipationService
{
public:
	ParticipationService(const SessionReadRepositoryInterface& session, const EventReadRepositoryInterface& eventRepository, ParticipationRepositoryInterface& participationRepository, AccountRepositoryInterface& accounts);
	std::vector<int> GetGuestEventIds(UserId actorId) const;
	std::map<std::string, std::optional<UserId>> GetInvitations(int id) const;
	void Invite(int id, std::string email) const;
	void Accept(int id, const std::string& email) const;
	void Create(int id, std::string text) const;
	std::vector<Message> GetParticipationMessages(int id) const;
	bool HasAccess(int id, UserId actorId) const;

private:
	Participation LoadParticipation(int id) const;
	Account VerifyAccount(const std::optional<Account> &account) const;
	Birthday VerifyEvent(const std::optional<Birthday> &event) const;

	AccountRepositoryInterface& m_accounts;
	const SessionReadRepositoryInterface& m_session;
	const EventReadRepositoryInterface& m_eventRepository;
	ParticipationRepositoryInterface& m_participationRepository;
};

#endif // OOD_PARTICIPATIONSERVICE_H
