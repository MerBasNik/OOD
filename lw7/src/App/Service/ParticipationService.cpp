//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "ParticipationService.h"
#include <utility>

ParticipationService::ParticipationService(const AccountDomainService& accountService, const BirthdayDomainService& birthdayService, const ParticipationDomainService& participationService)
	: m_accountService(accountService)
	, m_birthdayService(birthdayService)
	, m_participationService(participationService)
{
}

bool ParticipationService::HasAccess(const int id, const UserId actorId) const
{
	return m_participationService.HasAccess(id, actorId);
}

void ParticipationService::Invite(const int id, std::string email) const
{
	const auto actor = m_accountService.Current();
	auto participation = m_participationService.Load(m_birthdayService.Require(id));
	participation.Invite(actor.m_userId, std::move(email));
	m_participationService.Save(participation);
}

void ParticipationService::Accept(const int id, const std::string& email) const
{
	const auto actor = m_accountService.Current();
	auto participation = m_participationService.Load(m_birthdayService.Require(id));
	const bool firstAcceptance = participation.Accept(actor, email);
	m_participationService.Save(participation);
	if (firstAcceptance)
	{
		m_accountService.Notify(participation.GetOrganizer(), email + " принял приглашение на праздник " + std::to_string(id));
	}
}

void ParticipationService::Create(const int id, std::string text) const
{
	const auto actor = m_accountService.Current();
	auto participation = m_participationService.Load(m_birthdayService.Require(id));
	participation.Create(actor.m_userId, std::move(text));
	m_participationService.Save(participation);
}

std::vector<Message> ParticipationService::GetParticipationMessages(const int id) const
{
	const auto actor = m_accountService.Current();
	return m_participationService.Load(m_birthdayService.Require(id)).GetParticipationMessages(actor.m_userId);
}

std::vector<int> ParticipationService::GetGuestBirthdayIds(const UserId actorId) const
{
	return m_participationService.GuestBirthdayIds(actorId);
}

std::map<std::string, std::optional<UserId>> ParticipationService::GetInvitations(const int id) const
{
	const auto actor = m_accountService.Current();
	return m_participationService.Load(m_birthdayService.Require(id)).GetInvitations(actor.m_userId);
}
