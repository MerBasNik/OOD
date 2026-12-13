//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "ParticipationService.h"
#include <utility>

ParticipationService::ParticipationService(const SessionReadRepositoryInterface& session, const EventReadRepositoryInterface& eventRepository, ParticipationRepositoryInterface& participationRepository, AccountRepositoryInterface& accounts)
	: m_accounts(accounts)
	, m_session(session)
	, m_eventRepository(eventRepository)
	, m_participationRepository(participationRepository)
{
}

Participation ParticipationService::LoadParticipation(const int id) const
{
	const auto event = m_eventRepository.GetById(id);

	auto participation = m_participationRepository.Find(id);
	if (participation)
	{
		return *participation;
	}
	return Participation(event.GetId(), event.GetOwnerId(), event.GetOrganizerId());
}

bool ParticipationService::HasAccess(const int id, const UserId actorId) const
{
	return LoadParticipation(id).HasGuestAccess(actorId);
}

void ParticipationService::Invite(const int id, std::string email) const
{
	const auto actorOpt = m_session.GetCurrent();
	const auto actor = VerifyAccount(actorOpt);
	auto participation = LoadParticipation(id);
	participation.Invite(actor.m_userId, std::move(email));
	m_participationRepository.Save(participation);
}

void ParticipationService::Accept(const int id, const std::string& email) const
{
	const auto actorOpt = m_session.GetCurrent();
	const auto actor = VerifyAccount(actorOpt);
	auto participation = LoadParticipation(id);
	const bool firstAcceptance = participation.Accept(actor, email);
	m_participationRepository.Save(participation);
	if (firstAcceptance)
	{
		m_accounts.Notify(participation.GetOrganizer(), email + " принял приглашение на праздник " + std::to_string(id));
	}
}

void ParticipationService::Create(const int id, std::string text) const
{
	const auto actorOpt = m_session.GetCurrent();
	const auto actor = VerifyAccount(actorOpt);
	auto participation = LoadParticipation(id);
	participation.Create(actor.m_userId, std::move(text));
	m_participationRepository.Save(participation);
}

std::vector<Message> ParticipationService::GetParticipationMessages(const int id) const
{
	const auto actorOpt = m_session.GetCurrent();
	const auto actor = VerifyAccount(actorOpt);
	return LoadParticipation(id).GetParticipationMessages(actor.m_userId);
}

std::vector<int> ParticipationService::GetGuestEventIds(const UserId actorId) const
{
	return m_participationRepository.GetGuestEventIds(actorId);
}

std::map<std::string, std::optional<UserId>> ParticipationService::GetInvitations(const int id) const
{
	const auto actorOpt = m_session.GetCurrent();
	const auto actor = VerifyAccount(actorOpt);
	return LoadParticipation(id).GetInvitations(actor.m_userId);
}

Account ParticipationService::VerifyAccount(const std::optional<Account> &account) const
{
	if (!account)
	{
		throw std::runtime_error("Сначала войдите в аккаунт");
	}
	return *account;
}

Birthday ParticipationService::VerifyEvent(const std::optional<Birthday> &event) const
{
	if (!event)
	{
		throw std::runtime_error("Праздник с таким номером не найден");
	}
	return *event;
}
