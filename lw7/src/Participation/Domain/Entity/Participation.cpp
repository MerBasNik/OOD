//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Participation/Domain/Entity/Participation.h"
#include <stdexcept>
#include <utility>

Participation::Participation(const int birthdayId, const UserId birthdayBoyId)
	: Participation(birthdayId, birthdayBoyId, birthdayBoyId)
{
}

Participation::Participation(const int birthdayId, const UserId birthdayBoyId, const UserId organizer)
	: m_birthdayId(birthdayId)
	, m_organizerId(organizer)
	, m_birthdayBoyId(birthdayBoyId)
{
}

void Participation::Invite(const UserId userId, std::string email)
{
	RequireManager(userId);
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
	if (userId == m_birthdayBoyId)
	{
		return false;
	}
	if (userId == m_organizerId)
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

void Participation::Create(const User& author, std::string text)
{
	RequireParticipationAccess(author.m_userId);
	if (text.find_first_not_of(" \t\r\n") == std::string::npos)
	{
		throw std::invalid_argument("Введите текст сообщения");
	}
	m_messages.push_back({ GetBirthdayId(), author.m_userId, author.m_name, std::move(text) });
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

void Participation::RequireManager(const UserId userId) const
{
	if (userId != m_birthdayBoyId && userId != m_organizerId)
	{
		throw std::runtime_error("Управлять приглашениями могут только организатор и именинник этого праздника");
	}
}

void Participation::VerifyUserAccept(const UserId userId) const
{
	if (userId == m_birthdayBoyId)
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
	RequireManager(userId);
	return m_invitations;
}

UserId Participation::GetOrganizerId() const
{
	return m_organizerId;
}
