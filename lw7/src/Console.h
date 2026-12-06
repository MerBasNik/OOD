//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_CONSOLE_H
#define OOD_CONSOLE_H

#include "App/Service/EventService.h"
#include "App/Service/ParticipationService.h"
#include <sstream>

class SessionService;

void Help();
void Run(const std::string& command, std::istream& args, const SessionService& sessionService,
	const EventService& eventService, const ParticipationService& participationService);

#endif // OOD_CONSOLE_H
