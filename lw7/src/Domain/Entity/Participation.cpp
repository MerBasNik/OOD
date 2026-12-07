//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Participation.h"
#include <stdexcept>
#include <utility>

Participation::Participation(const int eventId, const int ownerId)
	: m_eventId(eventId)
	, m_ownerId(ownerId)
{
}

void Participation::Invite(const int actorId, std::string email)
{
	VerifyEventOwner(actorId);
	m_invitations.insert({ std::move(email), std::nullopt });
}

void Participation::Accept(const Account& actor, const std::string& email)
{
	VerifyAccountAccept(actor.m_userId);
	VerifyConfirmedEmail(actor, email);
	auto invitation = m_invitations.find(email);
	if (invitation == m_invitations.end())
	{
		throw std::runtime_error("На этот адрес нет приглашения на выбранный праздник");
	}
	auto& accepted = invitation->second;
	if (accepted && *accepted != actor.m_userId)
	{
		throw std::runtime_error("Это приглашение уже принято с другого аккаунта");
	}
	accepted = actor.m_userId;
}

bool Participation::HasGuestAccess(const int actorId) const
{
	if (actorId == m_ownerId)
	{
		return false;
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

void Participation::RequireParticipationAccess(const int actorId) const
{
	VerifyAccountAccept(actorId);
	VerifyAccountAccess(actorId);
}

void Participation::Create(const int actorId, std::string text)
{
	RequireParticipationAccess(actorId);
	m_messages.push_back({ GetEventId(), actorId, std::move(text) });
}

const std::vector<Message>& Participation::GetParticipationMessages(const int actorId) const
{
	RequireParticipationAccess(actorId);
	return m_messages;
}

int Participation::GetEventId() const
{
	return m_eventId;
}

void Participation::VerifyEventOwner(const int actorId) const
{
	if (actorId != m_ownerId)
	{
		throw std::runtime_error("Управлять этим праздником может только именинник");
	}
}

void Participation::VerifyAccountAccept(const int actorId) const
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

void Participation::VerifyAccountAccess(const int actorId) const
{
	if (!HasGuestAccess(actorId))
	{
		throw std::runtime_error("Сначала примите приглашение на этот праздник");
	}
}
