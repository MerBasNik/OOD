//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_INBOXDOMAINSERVICE_H
#define OOD_INBOXDOMAINSERVICE_H

#include "Notifications/Domain/Repository/INotificationRepository.h"

class NotificationDomainService
{
public:
	explicit NotificationDomainService(INotificationRepository& notificationRepository);
	void Notify(RecipientId user, const std::string &message)const;
	std::vector<std::string> Inbox(RecipientId user) const;

private:
	INotificationRepository& m_notificationRepository;
};

#endif //OOD_INBOXDOMAINSERVICE_H
