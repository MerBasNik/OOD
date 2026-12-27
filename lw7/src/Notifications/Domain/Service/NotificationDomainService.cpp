//
// Created by Вадим Патрушев on 20.12.2026.
//

#include "NotificationDomainService.h"

NotificationDomainService::NotificationDomainService(INotificationRepository& notificationRepository)
	: m_notificationRepository(notificationRepository)
{
}

void NotificationDomainService::Notify(const RecipientId user, const std::string &message) const
{
	m_notificationRepository.Notify(user, message);
}

std::vector<std::string> NotificationDomainService::Inbox(const RecipientId user) const
{
	return m_notificationRepository.Inbox(user);
}