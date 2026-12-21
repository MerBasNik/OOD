//
// Created by Вадим Патрушев on 21.12.2026.
//

#include "Chat/Infrastructure/Repository/ChatRepository.h"
#include <utility>

Chat* ChatRepository::GetChat(const int birthdayId)
{
	const auto it = m_chats.find(birthdayId);
	return it == m_chats.end() ? nullptr : &it->second;
}

void ChatRepository::Save(Chat chat)
{
	const int birthdayId = chat.GetBirthdayId();
	m_chats.insert_or_assign(birthdayId, std::move(chat));
}
