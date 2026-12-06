//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Console.h"
#include "App/Service/SessionService.h"
#include <iostream>
#include <sstream>

void Help()
{
	std::cout << "user <anna|boris|vera> - сменить аккаунт\n"
				 "events - доступные праздники\n"
				 "invite <праздник> <почта> - пригласить\n"
				 "accept <праздник> - принять приглашение на свою почту\n"
				 "wishes <праздник> - открыть пожелания\n"
				 "post <праздник> <текст> - написать сообщение\n"
				 "chat <праздник> - открыть переписку\n"
				 "read <праздник> <номер> - открыть сообщение\n"
				 "help - команды"
			  << std::endl;
}

static void RequireArgument(const std::istream& input)
{
	if (!input)
	{
		throw std::invalid_argument("Проверьте аргументы команды");
	}
}

static int ReadEventId(std::istream& args)
{
	int id;
	RequireArgument(args >> id);
	return id;
}

static void SwitchUser(std::istream& args, const SessionService& sessionService)
{
	std::string user;
	RequireArgument(args >> user);
	sessionService.SwitchUser(user);
	std::cout << "Текущий пользователь " << user << std::endl;
}

static void ListEvents(const EventService& eventService)
{
	const auto events = eventService.GetVisibleEvents();
	if (events.empty())
	{
		std::cout << "Доступных праздников пока нет" << std::endl;
	}
	for (const auto& event : events)
	{
		std::cout << event.m_eventId << " - " << event.m_name << std::endl;
	}
}

static void InviteGuest(std::istream& args, const ParticipationService& participationService)
{
	const int id = ReadEventId(args);
	std::string email;
	RequireArgument(args >> email);
	participationService.Invite(id, email);
	std::cout << "Приглашение отправлено" << std::endl;
}

static void AcceptInvitation(std::istream& args, const SessionService& sessionService, const ParticipationService& participationService)
{
	const int id = ReadEventId(args);
	participationService.Accept(id, sessionService.ConfirmedEmail());
	std::cout << "Приглашение принято" << std::endl;
}

static void ShowWishes(std::istream& args, const EventService& eventService)
{
	const int id = ReadEventId(args);
	for (const auto& wish : eventService.GetWishes(id))
	{
		std::cout << wish << std::endl;
	}
}

static void PostMessage(std::istream& args, const ParticipationService& participationService)
{
	const int id = ReadEventId(args);
	std::string text;

	std::getline(args, text);
	if (text.empty())
	{
		throw std::invalid_argument("Введите текст сообщения");
	}
	participationService.Create(id, text);
	std::cout << "Сообщение отправлено" << std::endl;
}

static void ShowParticipationMessages(std::istream& args, const ParticipationService& participationService)
{
	const int id = ReadEventId(args);
	const auto& messages = participationService.GetParticipationMessages(id);
	if (messages.empty())
	{
		std::cout << "В обсуждении пока нет сообщений" << std::endl;
	}
	for (const auto& message : messages)
	{
		std::cout << "<" << message.m_author << ">" << message.m_text << std::endl;
	}
}

void Run(const std::string& command, std::istream& args, const SessionService& sessionService,
	const EventService& eventService, const ParticipationService& participationService)
{
	if (command == "help")
	{
		Help();
	}
	else if (command == "user")
	{
		SwitchUser(args, sessionService);
	}
	else if (command == "events")
	{
		ListEvents(eventService);
	}
	else if (command == "invite")
	{
		InviteGuest(args, participationService);
	}
	else if (command == "accept")
	{
		AcceptInvitation(args, sessionService, participationService);
	}
	else if (command == "wishes")
	{
		ShowWishes(args, eventService);
	}
	else if (command == "post")
	{
		PostMessage(args, participationService);
	}
	else if (command == "chat")
	{
		ShowParticipationMessages(args, participationService);
	}
	else
	{
		throw std::invalid_argument("Неизвестная команда");
	}
}
