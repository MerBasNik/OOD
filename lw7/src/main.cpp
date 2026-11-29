//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "App/EventService.h"
#include "App/ParticipationService.h"
#include "App/SessionService.h"
#include "Console.h"
#include "Infrastructure/EventRepository.h"
#include "Infrastructure/ParticipationRepository.h"
#include "Infrastructure/Session.h"
#include "MockData.h"
#include <iostream>

int main()
{
	Session session;
	SessionService sessionService(session, MockAccounts());
	EventRepository eventRepository;
	ParticipationRepository participationRepository;
	ParticipationService participationService{ session, eventRepository, participationRepository };
	EventService eventService{ session, eventRepository, participationService };

	LoadMockEvents(eventService, sessionService);

	std::cout << "Праздник Анны — 1, Бориса — 2.\n"
				 "Учебные адреса: anna@example.com, boris@example.com, vera@example.com"
			  << std::endl;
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
			Run(command, args, sessionService, eventService, participationService);
		}
		catch (const std::exception& error)
		{
			std::cout << "Ошибка: " << error.what() << '\n';
		}
	}
}
