//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "../ParticipationService.h"
#include "../../Infrastructure/Repository/EventRepository.h"
#include <utility>

ParticipationService::ParticipationService(const Session& session, const EventReadRepositoryInterface& eventRepository, ParticipationRepository& participationRepository)
	: m_session(session)
	, m_eventRepository(eventRepository)
	, m_participationRepository(participationRepository)
{
}

Participation ParticipationService::LoadParticipation(const int id) const
{
	const auto event = m_eventRepository.Load(id);

	auto participation = m_participationRepository.Find(id);
	if (participation)
	{
		return *participation;
	}
	return Participation(event.GetId(), event.GetOwnerId());
}

bool ParticipationService::HasAccess(const int id, const int actorId) const
{
	return LoadParticipation(id).HasGuestAccess(actorId);
}

void ParticipationService::Invite(const int id, std::string email) const
{
	const auto actor = m_session.Current();
	auto participation = LoadParticipation(id);
	participation.Invite(actor.m_userId, std::move(email));
	m_participationRepository.Save(participation);
}

void ParticipationService::Accept(const int id, const std::string& email) const
{
	const auto actor = m_session.Current();
	auto participation = LoadParticipation(id);
	participation.Accept(actor, email);
	m_participationRepository.Save(participation);
}

void ParticipationService::Create(const int id, std::string text) const
{
	const auto actor = m_session.Current();
	auto participation = LoadParticipation(id);
	participation.Create(actor.m_userId, std::move(text));
	m_participationRepository.Save(participation);
}

std::vector<Message> ParticipationService::GetParticipationMessages(const int id) const
{
	const auto actor = m_session.Current();
	return LoadParticipation(id).GetParticipationMessages(actor.m_userId);
}
