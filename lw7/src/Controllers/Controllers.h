//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_CONTROLLERS_H
#define OOD_CONTROLLERS_H

#include "Controllers/AuthorizeController.h"
#include "Controllers/NotificationsController.h"
#include "Controllers/BirthdayController.h"
#include "Controllers/ParticipationController.h"
#include "Controllers/ChatController.h"
#include <string>

void Help();
void Run(
	const std::string& command,
	std::istream& args,
	const AuthorizeController& authorizeController,
	const NotificationsController& notificationsController,
	const BirthdayController& birthdayController,
	const ParticipationController& participationController,
	const ChatController& chatController
);

#endif // OOD_CONTROLLERS_H
