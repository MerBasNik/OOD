//
// Created by Вадим Патрушев on 21.12.2026.
//

#include "Chat/Domain/Service/ChatDomainService.h"
#include <utility>

ChatDomainService::ChatDomainService(ChatRepositoryInterface& repository)
	: m_repository(repository)
{
}

void ChatDomainService::Post(const int birthdayId, const User& author, std::string text) const
{
	if (auto* chat = m_repository.GetChat(birthdayId))
	{
		chat->Post(author, std::move(text));
		return;
	}
	Chat chat(birthdayId);
	chat.Post(author, std::move(text));
	m_repository.Save(std::move(chat));
}

std::vector<Message> ChatDomainService::GetMessages(const int birthdayId) const
{
	const auto* chat = m_repository.GetChat(birthdayId);
	if (!chat)
	{
		return {};
	}
	return chat->GetMessages();
}
