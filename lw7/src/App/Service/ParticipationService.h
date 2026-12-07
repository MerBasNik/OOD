//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_PARTICIPATIONSERVICE_H
#define OOD_PARTICIPATIONSERVICE_H

#include "../../Domain/Entity/Participation.h"
#include "../../Domain/Repository/EventReadRepositoryInterface.h"
#include "../../Domain/Repository/ParticipationRepositoryInterface.h"
#include "../../Domain/Repository/SessionReadRepositoryInterface.h"
#include <string>

class ParticipationService
{
public:
	std::vector<int> GetGuestEventIds(int actorId) const;
	ParticipationService(const SessionReadRepositoryInterface& session, const EventReadRepositoryInterface& eventRepository, ParticipationRepositoryInterface& participationRepository);
	void Invite(int id, std::string email) const;
	void Accept(int id, const std::string& email) const;
	void Create(int id, std::string text) const;
	std::vector<Message> GetParticipationMessages(int id) const;
	bool HasAccess(int id, int actorId) const;

private:
	Participation LoadParticipation(int id) const;

	const SessionReadRepositoryInterface& m_session;
	const EventReadRepositoryInterface& m_eventRepository;
	ParticipationRepositoryInterface& m_participationRepository;
};

#endif // OOD_PARTICIPATIONSERVICE_H
