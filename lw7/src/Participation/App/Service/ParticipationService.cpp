//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Participation/App/Service/ParticipationService.h"
#include "Notifications/App/Service/NotificationAppService.h"
#include <utility>

ParticipationService::ParticipationService(
	const AuthorizeAppService& authorizeAppService,
	const BirthdayDomainService& birthdayService,
	const ParticipationDomainService& participationService,
	NotificationAppService& inboxService
)
	: m_authorizeAppService(authorizeAppService)
	, m_birthdayService(birthdayService)
	, m_participationService(participationService)
	, m_inboxService(inboxService)
{
}

bool ParticipationService::HasAccess(const int id, const UserId userId) const
{
	return m_participationService.HasAccess(id, userId);
}

void ParticipationService::Invite(const int id, std::string email) const
{
	const auto user = m_authorizeAppService.GetCurrent();
	auto participation = m_participationService.Load(m_birthdayService.Require(id));
	participation.Invite(user, std::move(email));
	m_participationService.Save(participation);
}

void ParticipationService::Accept(const int id) const
{
	const auto user = m_authorizeAppService.GetCurrent();
	auto participation = m_participationService.Load(m_birthdayService.Require(id));
	const bool firstAcceptance = participation.Accept(user);
	m_participationService.Save(participation);
	if (firstAcceptance)
	{
		m_inboxService.Notify(participation.GetOrganizerId(), user.m_email + " принял приглашение на праздник " + std::to_string(id));
	}
}

User ParticipationService::RequireChatAccess(const int id) const
{
	const auto user = m_authorizeAppService.GetCurrent();
	const auto participation = m_participationService.Load(m_birthdayService.Require(id));
	participation.RequireChatAccess(user.m_userId);
	return user;
}

std::vector<int> ParticipationService::GetGuestBirthdayIds(const UserId userId) const
{
	return m_participationService.GuestBirthdayIds(userId);
}

std::map<std::string, std::optional<UserId>> ParticipationService::GetInvitations(const int id) const
{
	const auto user = m_authorizeAppService.GetCurrent();
	return m_participationService.Load(m_birthdayService.Require(id)).GetInvitations(user.m_userId);
}
