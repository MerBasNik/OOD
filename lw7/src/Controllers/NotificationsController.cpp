//
// Created by Вадим Патрушев on 20.12.2026.
//

#include "Controllers/NotificationsController.h"
#include <iostream>

NotificationsController::NotificationsController(const InboxAppService& service)
	: m_service(service)
{
}

void NotificationsController::Inbox() const
{
	for (const auto& message : m_service.Inbox())
	{
		std::cout << message << std::endl;
	}
}
