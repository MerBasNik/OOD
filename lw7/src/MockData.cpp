//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "MockData.h"
#include "App/Input/CreateEventInput.h"
#include "App/Service/EventService.h"
#include "App/Service/SessionService.h"

const std::map<std::string, Account>& MockAccounts()
{
	static const std::map<std::string, Account> accounts{
		{ "anna", { 1, "anna@example.com" } },
		{ "boris", { 2, "boris@example.com" } },
		{ "vera", { 3, "vera@example.com" } }
	};
	return accounts;
}

void LoadMockEvents(const EventService& eventService, const SessionService& sessionService)
{
	sessionService.SwitchUser("boris");
	eventService.Create(CreateEventInput(2, "Праздник Бориса", { "Велосипед" }));

	sessionService.SwitchUser("anna");
	eventService.Create(CreateEventInput(1, "Праздник Анны", { "Атлас" }));
}
