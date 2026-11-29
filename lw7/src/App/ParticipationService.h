//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_PARTICIPATIONSERVICE_H
#define OOD_PARTICIPATIONSERVICE_H

#include "../Infrastructure/ParticipationRepository.h"
#include "../Infrastructure/Session.h"
#include <string>

class EventRepository;

class ParticipationService
{
public:
	ParticipationService(const Session& session, const EventRepository& eventRepository, ParticipationRepository& participationRepository);
	void Invite(int id, std::string address) const;
	void Accept(int id, const std::string& address) const;
	void Create(int id, std::string text) const;
	std::vector<Message> GetParticipationMessages(int id) const;
	bool HasAccess(int id, int person) const;

private:
	Participation LoadParticipation(int id) const;

	const Session& m_session;
	const EventRepository& m_eventRepository;
	ParticipationRepository& m_participationRepository;
};

#endif // OOD_PARTICIPATIONSERVICE_H
