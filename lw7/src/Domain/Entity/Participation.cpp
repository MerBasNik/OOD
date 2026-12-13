//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Participation.h"
#include <stdexcept>
#include <utility>

Participation::Participation(const int birthdayId, const UserId ownerId)
	 : Participation(birthdayId, ownerId, ownerId)
{
}

Participation::Participation(const int birthdayId, const UserId ownerId, const UserId organizer)
	: m_birthdayId(birthdayId)
	, m_organizer(organizer)
	, m_ownerId(ownerId)
{
}

void Participation::Invite(const UserId actorId, std::string email)
{
	VerifyBirthdayOwner(actorId);
	m_invitations.insert({ std::move(email), std::nullopt });
}

bool Participation::Accept(const Account& actor, const std::string& email)
{
	VerifyAccountAccept(actor.m_userId);
	VerifyConfirmedEmail(actor, email);
	auto invitation = m_invitations.find(email);
	if (invitation == m_invitations.end())
	{
		throw std::runtime_error("На этот адрес нет приглашения на выбранный праздник");
	}
	auto& accept = invitation->second;
	if (accept && *accept != actor.m_userId)
	{
		throw std::runtime_error("Это приглашение уже принято с другого аккаунта");
	}
	const bool firstAccept = !accept;
	accept = actor.m_userId;
	return firstAccept;
}

bool Participation::HasGuestAccess(const UserId actorId) const
{
	if (actorId == m_ownerId)
	{
		return false;
	}
	if (actorId == m_organizer)
	{
		return true;
	}
	for (const auto& invitation : m_invitations)
	{
		if (invitation.second == actorId)
		{
			return true;
		}
	}
	return false;
}

void Participation::RequireParticipationAccess(const UserId actorId) const
{
	VerifyAccountAccept(actorId);
	VerifyAccountAccess(actorId);
}

void Participation::Create(const UserId actorId, std::string text)
{
	RequireParticipationAccess(actorId);
	m_messages.push_back({ GetBirthdayId(), actorId, std::move(text) });
}

const std::vector<Message>& Participation::GetParticipationMessages(const UserId actorId) const
{
	RequireParticipationAccess(actorId);
	return m_messages;
}

int Participation::GetBirthdayId() const
{
	return m_birthdayId;
}

void Participation::VerifyBirthdayOwner(const UserId actorId) const
{
	if (actorId != m_ownerId && actorId != m_organizer)
	{
		throw std::runtime_error("Управлять этим праздником может только именинник");
	}
}

void Participation::VerifyAccountAccept(const UserId actorId) const
{
	if (actorId == m_ownerId)
	{
		throw std::runtime_error("Просматривать обсуждение именинник не может");
	}
}

void Participation::VerifyConfirmedEmail(const Account& actor, const std::string& email)
{
	if (actor.m_confirmedEmail != email)
	{
		throw std::runtime_error("Подтвердите адрес почты, на который отправлено приглашение");
	}
}

void Participation::VerifyAccountAccess(const UserId actorId) const
{
	if (!HasGuestAccess(actorId))
	{
		throw std::runtime_error("Сначала примите приглашение на этот праздник");
	}
}

const std::map<std::string, std::optional<UserId>>& Participation::GetInvitations(const UserId actorId) const
{
	VerifyBirthdayOwner(actorId);
	return m_invitations;
}

UserId Participation::GetOrganizer() const
{
	return m_organizer;
}
