//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "App/Service/BirthdayService.h"
#include "App/Service/BirthdayQueryService.h"
#include "Infrastructure/Repository/AccountRepository.h"
#include "App/Service/ParticipationService.h"
#include "App/Service/SessionService.h"
#include "Infrastructure/Controller.h"
#include "Infrastructure/Repository/BirthdayRepository.h"
#include "Infrastructure/Repository/ParticipationRepository.h"
#include "Infrastructure/Repository/SessionRepository.h"
#include "Domain/MockData.h"
#include <iostream>

// TODO нужно продумать аутентификацию пользователей
// TODO убрать столбец про "Передаваемые сведения"
// TODO поправить формулировку в матрице доступа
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
	SessionRepository session;
	AccountRepository accounts(MockAccounts(), MockPasswords());
	BirthdayRepository birthdayRepository;
	ParticipationRepository participationRepository;
	AccountDomainService accountDomain{ session, accounts };
	BirthdayDomainService birthdayDomain{ birthdayRepository };
	ParticipationDomainService participationDomain{ participationRepository };
	ParticipationService participationService{ accountDomain, birthdayDomain, participationDomain };
	BirthdayService birthdayService{ accountDomain, birthdayDomain };
	BirthdayQueryService queries{ accountDomain, birthdayDomain, participationDomain };
	SessionService sessionService(accountDomain);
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
