//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_CONTROLLER_H
#define OOD_CONTROLLER_H

#include "../App/Service/BirthdayQueryService.h"
#include "../App/Service/BirthdayService.h"
#include "../App/Service/ParticipationService.h"
#include "App/Service/SessionService.h"
#include <sstream>

void Help();
void Run(const std::string& command, std::istream& args, const SessionService& sessionService,
	const BirthdayService& birthdayService, const BirthdayQueryService& queries, const ParticipationService& participationService);

#endif // OOD_CONTROLLER_H
