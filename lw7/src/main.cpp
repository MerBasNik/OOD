//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "App/Service/EventService.h"
#include "App/Service/EventQueryService.h"
#include "Infrastructure/Repository/AccountRepository.h"
#include "App/Service/ParticipationService.h"
#include "App/Service/SessionService.h"
#include "Controller.h"
#include "Infrastructure/Repository/EventRepository.h"
#include "Infrastructure/Repository/ParticipationRepository.h"
#include "Infrastructure/Repository/SessionRepository.h"
#include "MockData.h"
#include <iostream>

int main()
{
	SessionRepository session;
	AccountRepository accounts(MockAccounts());
	SessionService sessionService(session, accounts);
	EventRepository eventRepository;
	ParticipationRepository participationRepository;
	ParticipationService participationService{ session, eventRepository, participationRepository, accounts };
	EventService eventService{ session, eventRepository, accounts };
	EventQueryService queries{ session, eventRepository, participationService };

	LoadMockEvents(eventService, sessionService);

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
			Run(command, args, sessionService, eventService, queries, participationService);
		}
		catch (const std::exception& error)
		{
			std::cout << "Ошибка: " << error.what() << '\n';
		}
	}
}
