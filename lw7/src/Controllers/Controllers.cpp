//
// Created by Вадим Патрушев on 20.12.2026.
//

#include "Controllers/Controllers.h"
#include <iostream>
#include <stdexcept>

void Help()
{
	std::cout
		<< "login <логин> <пароль> - войти\n"
		<< "logout - выйти\n"
		<< "show name - показать моё имя\n"
		<< "inbox - мои уведомления\n"
		<< "create <логин именинника> <название> - создать праздник и обсуждение\n"
		<< "date <номер> <дд-мм-гггг> - изменить дату\n"
		<< "birthdays - доступные праздники\n"
		<< "wishes <праздник> - открыть пожелания\n"
		<< "people <номер> - участники и приглашенные\n"
		<< "invite <праздник> <почта> - пригласить\n"
		<< "accept <праздник> - принять приглашение на свою почту\n"
		<< "post <праздник> <текст> - написать сообщение\n"
		<< "chat <праздник> - открыть переписку\n"
		<< "help - команды\n";
}

void Run(
	const std::string& command,
	std::istream& args,
	const AuthorizeController& authorizeController,
	const NotificationsController& notificationsController,
	const BirthdayController& birthdayController,
	const ParticipationController& participationController
)
{
	if (command == "help")
	{
		Help();
	}
	else if (command == "login")
	{
		authorizeController.Login(args);
	}
	else if (command == "logout")
	{
		authorizeController.Logout();
	}
	else if (command == "show name")
	{
		authorizeController.GetCurrentUserName();
	}
	else if (command == "inbox")
	{
		notificationsController.Inbox();
	}
	else if (command == "create")
	{
		birthdayController.Create(args);
	}
	else if (command == "date")
	{
		birthdayController.SetDate(args);
	}
	else if (command == "birthdays")
	{
		birthdayController.ListBirthdays();
	}
	else if (command == "wishes")
	{
		birthdayController.ShowWishes(args);
	}
	else if (command == "people")
	{
		participationController.ShowPeople(args);
	}
	else if (command == "invite")
	{
		participationController.Invite(args);
	}
	else if (command == "accept")
	{
		participationController.Accept(args);
	}
	else if (command == "post")
	{
		participationController.Post(args);
	}
	else if (command == "chat")
	{
		participationController.ShowChat(args);
	}
	else
	{
		throw std::invalid_argument("Неизвестная команда");
	}
}
