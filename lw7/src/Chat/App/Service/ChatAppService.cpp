//
// Created by Вадим Патрушев on 21.12.2026.
//

#include "Chat/App/Service/ChatAppService.h"
#include <utility>

ChatAppService::ChatAppService(const ParticipationService& participation, const ChatDomainService& chat)
	: m_participation(participation)
	, m_chat(chat)
{
}

void ChatAppService::Post(const int birthdayId, std::string text) const
{
	const auto author = m_participation.RequireChatAccess(birthdayId);
	m_chat.Post(birthdayId, author, std::move(text));
}

std::vector<Message> ChatAppService::GetMessages(const int birthdayId) const
{
	m_participation.RequireChatAccess(birthdayId);
	return m_chat.GetMessages(birthdayId);
}
