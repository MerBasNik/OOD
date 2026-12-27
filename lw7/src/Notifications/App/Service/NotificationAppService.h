//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_INBOXAPPSERVICE_H
#define OOD_INBOXAPPSERVICE_H

#include "Authorize/App/Service/AuthorizeAppService.h"
#include "Notifications/Domain/Service/NotificationDomainService.h"

#include <vector>

class NotificationAppService
{
public:
	NotificationAppService(
		const NotificationDomainService& notificationDomainService,
		const AuthorizeAppService& authorizeAppService
	);
	void Notify(UserId user, const std::string &message)const;
	std::vector<std::string> Inbox() const;

private:
	const NotificationDomainService& m_notificationDomainService;
	const AuthorizeAppService& m_authorizeAppService;
};

#endif //OOD_INBOXAPPSERVICE_H
