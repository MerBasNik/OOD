//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Birthday/App/Service/BirthdayQueryService.h"
#include "Birthday/App/Service/BirthdayService.h"
#include "Participation/App/Service/ParticipationService.h"
#include "Chat/App/Service/ChatAppService.h"
#include "Chat/Infrastructure/Repository/ChatRepository.h"
#include "Authorize/App/Service/AuthorizeAppService.h"
#include "Authorize/Infrastructure/Repository/AuthorizeRepository.h"
#include "User/App/Service/UserAppService.h"
#include "Authorize/Data/MockPasswords.h"
#include "User/Data/MockData.h"
#include "Controllers/Controllers.h"
#include "Birthday/Infrastructure/Repository/BirthdayRepository.h"
#include "Participation/Infrastructure/Repository/ParticipationRepository.h"
#include "Notifications/Infrastructure/Repository/InboxRepository.h"
#include "User/Infrastructure/Repository/UserRepository.h"
#include <iostream>
#include <sstream>

// TODO выделить для каждого контекста на верхнем уровне папки
// TODO выделить в отдельный контекст inbox
// TODO почему можно отправить приглашение самому себе
// TODO уточнить название именинника и владельца мероприятия
// TODO при выводе сообщения показывать име его отправителя
// TODO протестировать сценарии
// TODO почему не принимается приглашение

int main()
{
	UserRepository users(MockUsers());
	AuthorizeRepository authorizeRepository{ users, MockPasswords() };
	BirthdayRepository birthdayRepository;
	ParticipationRepository participationRepository;
	InboxRepository inbox;
	InboxDomainService inboxDomain{ inbox };
	UserDomainService userDomainService{ users };
	UserAppService userAppService{ userDomainService };
	AuthorizeDomainService authorizeDomainService{ authorizeRepository };
	AuthorizeAppService authorizeAppService{ authorizeDomainService };
	InboxAppService inboxService{ inboxDomain, authorizeAppService };
	BirthdayDomainService birthdayDomain{ birthdayRepository };
	ParticipationDomainService participationDomain{ participationRepository };
	ParticipationService participationService{ authorizeAppService, birthdayDomain, participationDomain, inboxService };
	ChatRepository chatRepository;
	ChatDomainService chatDomain{ chatRepository };
	ChatAppService chatService{ participationService, chatDomain };
	BirthdayService birthdayService{ userAppService, authorizeAppService, birthdayDomain, inboxService };
	BirthdayQueryService queries{ participationRepository, birthdayRepository, authorizeRepository };
	LoadMockBirthdays(birthdayDomain);

	const AuthorizeController authorizeController{ authorizeAppService };
	const NotificationsController notificationsController{ inboxService };
	const BirthdayController birthdayController{ birthdayService, queries };
	const ParticipationController participationController{ participationService };
	const ChatController chatController{ chatService };

	std::cout << "Праздник Анны - 1, Бориса - 2.\nУчебные адреса: anna@gmail.com, boris@gmail.com, vera@gmail.com" << std::endl;
	Help();

	std::string line;
	while (std::getline(std::cin, line))
	{
		std::istringstream args(line);
		std::string command;
		if (!(args >> command))
		{
			continue;
		}
		try
		{
			Run(command, args, authorizeController, notificationsController,
				birthdayController, participationController, chatController);
		}
		catch (const std::exception& error)
		{
			std::cout << "Ошибка: " << error.what() << std::endl;
		}
	}
}
