//
// Created by Вадим Патрушев on 20.12.2026.
//

#include "NotificationAppService.h"

NotificationAppService::NotificationAppService(
	const NotificationDomainService& notificationDomainService,
	const AuthorizeAppService& authorizeAppService
)
	: m_notificationDomainService(notificationDomainService)
	, m_authorizeAppService(authorizeAppService)
{
}

void NotificationAppService::Notify(const RecipientId user, const std::string &message) const
{
	m_notificationDomainService.Notify(user, message);
}

std::vector<std::string> NotificationAppService::Inbox() const
{
	return m_notificationDomainService.Inbox(m_authorizeAppService.GetCurrent().m_userId);
}
