//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "App/Service/BirthdayQueryService.h"
#include "App/Service/BirthdayService.h"
#include "App/Service/ParticipationService.h"
#include "App/Service/SessionService.h"
#include "Domain/MockData.h"
#include "Infrastructure/Controller.h"
#include "Infrastructure/Repository/BirthdayRepository.h"
#include "Infrastructure/Repository/ParticipationRepository.h"
#include "Infrastructure/Repository/SessionRepository.h"
#include "Infrastructure/Repository/UserRepository.h"
#include <iostream>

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
	SessionRepository sessionRepository;
	UserRepository users(MockUsers(), MockPasswords());
	BirthdayRepository birthdayRepository;
	ParticipationRepository participationRepository;
	UserService userService{ sessionRepository, users };
	BirthdayDomainService birthdayDomain{ birthdayRepository };
	ParticipationDomainService participationDomain{ participationRepository };
	ParticipationService participationService{ userService, birthdayDomain, participationDomain };
	BirthdayService birthdayService{ userService, birthdayDomain };
	BirthdayQueryService queries{ participationRepository, birthdayRepository, sessionRepository };
	SessionService sessionService(userService);
	LoadMockBirthdays(birthdayDomain);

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
			Run(command, args, sessionService, birthdayService, queries, participationService);
		}
		catch (const std::exception& error)
		{
			std::cout << "Ошибка: " << error.what() << '\n';
		}
	}
}
