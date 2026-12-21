//
// Created by Вадим Патрушев on 20.12.2026.
//

#include "Controllers/ParticipationController.h"
#include "Controllers/CommandInput.h"
#include <iostream>

ParticipationController::ParticipationController(const ParticipationService& service)
	: m_service(service)
{
}

void ParticipationController::ShowPeople(std::istream& args) const
{
	const auto invites = m_service.GetInvitations(ReadArgument<int>(args));
	if (invites.empty())
	{
		std::cout << "Приглашенных людей пока нет" << std::endl;
	}
	for (const auto& [email, user] : invites)
	{
		std::cout << email << (user ? " - участник" : " - приглашен") << std::endl;
	}
}

void ParticipationController::Invite(std::istream& args) const
{
	const int id = ReadArgument<int>(args);
	m_service.Invite(id, ReadArgument<std::string>(args));
	std::cout << "Приглашение отправлено" << std::endl;
}

void ParticipationController::Accept(std::istream& args) const
{
	m_service.Accept(ReadArgument<int>(args));
	std::cout << "Приглашение принято"  << std::endl;
}

void ParticipationController::Post(std::istream& args) const
{
	const int id = ReadArgument<int>(args);
	std::string text;
	std::getline(args >> std::ws, text);
	m_service.Create(id, text);
	std::cout << "Сообщение отправлено" << std::endl;
}

void ParticipationController::ShowChat(std::istream& args) const
{
	const auto messages = m_service.GetParticipationMessages(ReadArgument<int>(args));
	if (messages.empty())
	{
		std::cout << "В обсуждении пока нет сообщений" << std::endl;
	}
	for (const auto& message : messages)
	{
		std::cout << message.m_authorName << ": " << message.m_text << std::endl;
	}
}
