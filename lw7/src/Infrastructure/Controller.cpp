//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Controller.h"
#include "../App/Service/SessionService.h"
#include <iostream>
#include <sstream>

void Help()
{
	std::cout << "login <логин> - войти по паролю\nlogout - выйти\n"
				 "create <номер> <логин именинника> <название> - создать праздник и обсуждение\n"
				 "date <номер> <дд-мм-гггг> - изменить дату\n"
				 "people <номер> - участники и приглашенные\n"
				 "inbox - мои уведомления\n"
				 "birthdays - доступные праздники\n"
				 "invite <праздник> <почта> - пригласить\n"
				 "accept <праздник> - принять приглашение на свою почту\n"
				 "wishes <праздник> - открыть пожелания\n"
				 "post <праздник> <текст> - написать сообщение\n"
				 "chat <праздник> - открыть переписку\n"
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

static int ReadBirthdayId(std::istream& args)
{
	int id;
	RequireArgument(args >> id);
	return id;
}

static void Login(std::istream& args, const SessionService& sessionService)
{
	std::string user;
	RequireArgument(args >> user);
	std::cout << "Пароль: " << std::endl;
	std::string password;
	RequireArgument(args >> password);
	sessionService.Login(user, password);
	std::cout << "Текущий пользователь " << user << std::endl;
}

static void ListBirthdays(const BirthdayQueryService& birthdayService)
{
	const auto birthdays = birthdayService.GetVisibleBirthdays();
	if (birthdays.empty())
	{
		std::cout << "Доступных праздников пока нет" << std::endl;
	}
	for (const auto& birthday : birthdays)
	{
		std::cout << birthday.m_birthdayId << " - " << birthday.m_name << " " << birthday.m_date << std::endl;
	}
}

static void InviteGuest(std::istream& args, const ParticipationService& participationService)
{
	const int id = ReadBirthdayId(args);
	std::string email;
	RequireArgument(args >> email);
	participationService.Invite(id, email);
	std::cout << "Приглашение отправлено" << std::endl;
}

static void AcceptInvitation(std::istream& args, const SessionService& sessionService, const ParticipationService& participationService)
{
	const int id = ReadBirthdayId(args);
	participationService.Accept(id, sessionService.ConfirmedEmail());
	std::cout << "Приглашение принято" << std::endl;
}

static void ShowWishes(std::istream& args, const BirthdayQueryService& birthdayService)
{
	const int id = ReadBirthdayId(args);
	for (const auto& wish : birthdayService.GetWishes(id))
	{
		std::cout << wish << std::endl;
	}
}

static void PostMessage(std::istream& args, const ParticipationService& participationService)
{
	const int id = ReadBirthdayId(args);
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
	const int id = ReadBirthdayId(args);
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
	const BirthdayService& birthdayService, const BirthdayQueryService& queries, const ParticipationService& participationService)
{
	if (command == "help")
	{
		Help();
	}
	else if (command == "create")
	{
		const int id = ReadBirthdayId(args);
		std::string login, name;
		RequireArgument(args >> login);
		RequireArgument(std::getline(args >> std::ws, name));
		birthdayService.CreateFor(id, login, name);
	}
	else if (command == "date")
	{
		const int id = ReadBirthdayId(args);
		std::string date;
		RequireArgument(args >> date);
		birthdayService.SetDate(id, date);
	}
	else if (command == "people")
	{
		for (const auto& [email, user] : participationService.GetInvitations(ReadBirthdayId(args)))
		{
			std::cout << email << (user ? " - участник" : " - приглашен") << '\n';
		}
	}
	else if (command == "inbox")
	{
		for (const auto& message : sessionService.Inbox())
		{
			std::cout << message << '\n';
		}
	}
	else if (command == "login")
	{
		Login(args, sessionService);
	}
	else if (command == "logout")
	{
		sessionService.Logout();
	}
	else if (command == "birthdays")
	{
		ListBirthdays(queries);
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
		ShowWishes(args, queries);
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
