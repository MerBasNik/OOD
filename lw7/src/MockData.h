//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_MOCKDATA_H
#define OOD_MOCKDATA_H

#include "App/Service/SessionService.h"
#include "Domain/Types/Account.h"
#include <map>
#include <string>

class EventService;

const std::map<std::string, Account>& MockAccounts();
void LoadMockEvents(const EventService& eventService, const SessionService& sessionService);

#endif // OOD_MOCKDATA_H
