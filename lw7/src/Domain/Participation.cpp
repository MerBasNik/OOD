//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Participation.h"
#include <stdexcept>
#include <utility>

Participation::Participation(int eventId, int ownerId)
	: m_eventId(eventId)
	, m_ownerId(ownerId)
{
}

void Participation::Invite(const int actor, std::string address)
{
	if (actor != m_ownerId)
	{
		throw std::runtime_error("Управлять этим праздником может только именинник");
	}

	m_invitations.insert({ std::move(address), std::nullopt });
}

void Participation::Accept(const Account& actor, const std::string& address)
{
	if (actor.m_confirmedEmail != address)
	{
		throw std::runtime_error("Подтвердите адрес электронной почты, на который отправлено приглашение");
	}
	auto invitation = m_invitations.find(address);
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

bool Participation::HasGuestAccess(const int actor) const
{
	if (actor == m_ownerId)
	{
		return false;
	}
	for (const auto& invitation : m_invitations)
	{
		if (invitation.second == actor)
		{
			return true;
		}
	}
	return false;
}

void Participation::RequireParticipationAccess(const int actor) const
{
	if (actor == m_ownerId)
	{
		throw std::runtime_error("Обсуждение этого праздника закрыто для именинника");
	}
	if (!HasGuestAccess(actor))
	{
		throw std::runtime_error("Сначала примите приглашение на этот праздник");
	}
}

void Participation::Create(const int actor, std::string text)
{
	RequireParticipationAccess(actor);
	m_messages.push_back({ GetId(), actor, std::move(text) });
}

std::vector<Message> Participation::GetParticipationMessages(const int actor) const
{
	RequireParticipationAccess(actor);
	return m_messages;
}

int Participation::GetId() const
{
	return m_eventId;
}
