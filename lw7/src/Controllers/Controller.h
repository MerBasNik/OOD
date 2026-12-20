//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_CONTROLLER_H
#define OOD_CONTROLLER_H

#include "Event/App/Service/BirthdayQueryService.h"
#include "Event/App/Service/BirthdayService.h"
#include "Participation/App/Service/ParticipationService.h"
#include "Account/App/Service/AccountService.h"
#include <sstream>

void Help();
void Run(
	const std::string& command,
	std::istream& args,
	const AccountService& accountService,
	const BirthdayService& birthdayService,
	const BirthdayQueryService& queries,
	const ParticipationService& participationService
);

#endif // OOD_CONTROLLER_H
