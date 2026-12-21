//
// Created by Вадим Патрушев on 21.12.2026.
//

#include "Controllers/ChatController.h"
#include "Controllers/CommandInput.h"
#include <iostream>

ChatController::ChatController(const ChatAppService& service)
	: m_service(service)
{
}

void ChatController::Post(std::istream& args) const
{
	const int id = ReadArgument<int>(args);
	std::string text;
	std::getline(args >> std::ws, text);
	m_service.Post(id, text);
	std::cout << "Сообщение отправлено" << std::endl;
}

void ChatController::ShowChat(std::istream& args) const
{
	const auto messages = m_service.GetMessages(ReadArgument<int>(args));
	if (messages.empty())
	{
		std::cout << "В обсуждении пока нет сообщений" << std::endl;
	}
	for (const auto& message : messages)
	{
		std::cout << message.m_authorName << ": " << message.m_text << std::endl;
	}
}
