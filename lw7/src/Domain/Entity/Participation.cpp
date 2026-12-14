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

void Participation::Invite(const UserId userId, std::string email)
{
	VerifyBirthdayOwner(userId);
	m_invitations.insert({ std::move(email), std::nullopt });
}

bool Participation::Accept(const User& user, const std::string& email)
{
	VerifyUserAccept(user.m_userId);
	VerifyConfirmedEmail(user, email);
	const auto invitation = m_invitations.find(email);
	if (invitation == m_invitations.end())
	{
		throw std::runtime_error("На этот адрес нет приглашения на выбранный праздник");
	}
	auto& accept = invitation->second;
	if (accept && *accept != user.m_userId)
	{
		throw std::runtime_error("Это приглашение уже принято с другого аккаунта");
	}
	const bool firstAccept = !accept;
	accept = user.m_userId;
	return firstAccept;
}

bool Participation::HasGuestAccess(const UserId userId) const
{
	if (userId == m_ownerId)
	{
		return false;
	}
	if (userId == m_organizer)
	{
		return true;
	}
	for (const auto& invitation : m_invitations)
	{
		if (invitation.second == userId)
		{
			return true;
		}
	}
	return false;
}

void Participation::RequireParticipationAccess(const UserId userId) const
{
	VerifyUserAccept(userId);
	VerifyUserAccess(userId);
}

void Participation::Create(const UserId userId, std::string text)
{
	RequireParticipationAccess(userId);
	m_messages.push_back({ GetBirthdayId(), userId, std::move(text) });
}

const std::vector<Message>& Participation::GetParticipationMessages(const UserId userId) const
{
	RequireParticipationAccess(userId);
	return m_messages;
}

int Participation::GetBirthdayId() const
{
	return m_birthdayId;
}

void Participation::VerifyBirthdayOwner(const UserId userId) const
{
	if (userId != m_ownerId && userId != m_organizer)
	{
		throw std::runtime_error("Управлять этим праздником может только именинник");
	}
}

void Participation::VerifyUserAccept(const UserId userId) const
{
	if (userId == m_ownerId)
	{
		throw std::runtime_error("Просматривать обсуждение именинник не может");
	}
}

void Participation::VerifyConfirmedEmail(const User& user, const std::string& email)
{
	if (user.m_confirmedEmail != email)
	{
		throw std::runtime_error("Подтвердите адрес почты, на который отправлено приглашение");
	}
}

void Participation::VerifyUserAccess(const UserId userId) const
{
	if (!HasGuestAccess(userId))
	{
		throw std::runtime_error("Сначала примите приглашение на этот праздник");
	}
}

const std::map<std::string, std::optional<UserId>>& Participation::GetInvitations(const UserId userId) const
{
	VerifyBirthdayOwner(userId);
	return m_invitations;
}

UserId Participation::GetOrganizer() const
{
	return m_organizer;
}
