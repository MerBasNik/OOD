//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Birthday/App/Service/BirthdayQueryService.h"
#include "Birthday/App/Service/BirthdayService.h"
#include "Participation/App/Service/ParticipationService.h"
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

// TODO нужно продумать аутентификацию пользователей
// TODO убрать столбец про "Передаваемые сведения"
// TODO поправить формулировку в связи контекстов
// TODO добавить разделение на роли: организатор, участник, именинник
// TODO добавить возможность указывать дату дня рождения (это может сделать именинник или организатор встречи)
// TODO добавить просмотр списка участников и приглашенных
// TODO добавить базу созданных мероприятий и мероприятий в которых участвовал человек. Они будут показываться для каждого аккаунта
// TODO подумать над возможностью создания мероприятия простым участником с выбором именинника
// TODO добавить возможность отправки уведомлений, когда пользователь принял приглашение, когда кто-то создал чат и указал тебя именинником
// TODO дописать требования в файле по новым правилам. В самом начале указать какие задачи решает сервис и какой доступен функционал, что можно сделть, а что нельзя
// TODO вынести проверку ошибок из слоя инфраструктуры на слой домена
// TODO выделить отдельные query сервисы
// TODO перенести вызовы инфраструктцры из сервисов на слой домена
// TODO добавить отдельный тип для userId (using UserId = int;)
// TODO посмотреть, как переводится мероприятие, и заменить название сущности Birthday на новое, более понятное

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
	BirthdayService birthdayService{ userAppService, authorizeAppService, birthdayDomain, inboxService };
	BirthdayQueryService queries{ participationRepository, birthdayRepository, authorizeRepository };
	LoadMockBirthdays(birthdayDomain);

	const AuthorizeController authorizeController{ authorizeAppService };
	const NotificationsController notificationsController{ inboxService };
	const BirthdayController birthdayController{ birthdayService, queries };
	const ParticipationController participationController{ participationService };

	std::cout << "Праздник Анны - 1, Бориса - 2.\nУчебные адреса: anna@example.com, boris@example.com, vera@example.com" << std::endl;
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
				birthdayController, participationController);
		}
		catch (const std::exception& error)
		{
			std::cout << "Ошибка: " << error.what() << std::endl;
		}
	}
}
