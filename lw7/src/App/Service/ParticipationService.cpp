//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "ParticipationService.h"
#include <utility>

ParticipationService::ParticipationService(const UserService& userService, const BirthdayDomainService& birthdayService, const ParticipationDomainService& participationService)
	: m_userService(userService)
	, m_birthdayService(birthdayService)
	, m_participationService(participationService)
{
}

bool ParticipationService::HasAccess(const int id, const UserId userId) const
{
	return m_participationService.HasAccess(id, userId);
}

void ParticipationService::Invite(const int id, std::string email) const
{
	const auto user = m_userService.GetCurrent();
	auto participation = m_participationService.Load(m_birthdayService.Require(id));
	participation.Invite(user.m_userId, std::move(email));
	m_participationService.Save(participation);
}

void ParticipationService::Accept(const int id, const std::string& email) const
{
	const auto user = m_userService.GetCurrent();
	auto participation = m_participationService.Load(m_birthdayService.Require(id));
	const bool firstAcceptance = participation.Accept(user, email);
	m_participationService.Save(participation);
	if (firstAcceptance)
	{
		m_userService.Notify(participation.GetOrganizer(), email + " принял приглашение на праздник " + std::to_string(id));
	}
}

void ParticipationService::Create(const int id, std::string text) const
{
	const auto user = m_userService.GetCurrent();
	auto participation = m_participationService.Load(m_birthdayService.Require(id));
	participation.Create(user.m_userId, std::move(text));
	m_participationService.Save(participation);
}

std::vector<Message> ParticipationService::GetParticipationMessages(const int id) const
{
	const auto user = m_userService.GetCurrent();
	return m_participationService.Load(m_birthdayService.Require(id)).GetParticipationMessages(user.m_userId);
}

std::vector<int> ParticipationService::GetGuestBirthdayIds(const UserId userId) const
{
	return m_participationService.GuestBirthdayIds(userId);
}

std::map<std::string, std::optional<UserId>> ParticipationService::GetInvitations(const int id) const
{
	const auto user = m_userService.GetCurrent();
	return m_participationService.Load(m_birthdayService.Require(id)).GetInvitations(user.m_userId);
}
