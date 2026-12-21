//
// Created by Вадим Патрушев on 21.12.2026.
//

#include "Chat/Domain/Entity/Chat.h"
#include <stdexcept>
#include <utility>

Chat::Chat(const int birthdayId)
	: m_birthdayId(birthdayId)
{
}

int Chat::GetBirthdayId() const
{
	return m_birthdayId;
}

void Chat::Post(const User& author, std::string text)
{
	if (text.empty())
	{
		throw std::invalid_argument("Введите текст сообщения");
	}
	m_messages.push_back({ m_birthdayId, author.m_userId, author.m_name, std::move(text) });
}

const std::vector<Message>& Chat::GetMessages() const
{
	return m_messages;
}
