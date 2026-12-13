//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_CONTROLLER_H
#define OOD_CONTROLLER_H

#include "../App/Service/EventService.h"
#include "../App/Service/ParticipationService.h"
#include <../App/Service/SessionService.h>
#include <sstream>
#include "../App/Service/EventQueryService.h"

void Help();
void Run(const std::string& command, std::istream& args, const SessionService& sessionService,
	const EventService& eventService, const EventQueryService& queries, const ParticipationService& participationService);

#endif // c
