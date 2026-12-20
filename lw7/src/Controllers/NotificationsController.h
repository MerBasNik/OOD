//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_NOTIFICATIONSCONTROLLER_H
#define OOD_NOTIFICATIONSCONTROLLER_H

#include "Notifications/App/Service/InboxAppService.h"

class NotificationsController
{
public:
	explicit NotificationsController(const InboxAppService& service);
	void Inbox() const;

private:
	const InboxAppService& m_service;
};

#endif // OOD_NOTIFICATIONSCONTROLLER_H
