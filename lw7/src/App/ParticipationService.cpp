//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "ParticipationService.h"
#include "../Infrastructure/EventRepository.h"
#include <utility>

ParticipationService::ParticipationService(const Session& session, const EventRepository& eventRepository, ParticipationRepository& participationRepository)
	: m_session(session)
	, m_eventRepository(eventRepository)
	, m_participationRepository(participationRepository)
{
}

Participation ParticipationService::LoadParticipation(const int id) const
{
	const auto eventInfo = m_eventRepository.GetEventInfo(id);

	auto participation = m_participationRepository.Find(id);
	if (participation)
	{
		return *participation;
	}
	return Participation(eventInfo);
}

bool ParticipationService::HasAccess(const int id, const int person) const
{
	return LoadParticipation(id).HasGuestAccess(person);
}

void ParticipationService::Invite(const int id, std::string address) const
{
	const auto actor = m_session.Current();
	auto participation = LoadParticipation(id);
	participation.Invite(actor.m_userId, std::move(address));
	m_participationRepository.Save(participation);
}

void ParticipationService::Accept(const int id, const std::string& address) const
{
	const auto actor = m_session.Current();
	auto participation = LoadParticipation(id);
	participation.Accept(actor, address);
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
