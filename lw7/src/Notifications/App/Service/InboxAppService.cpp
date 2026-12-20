//
// Created by Вадим Патрушев on 20.12.2026.
//

#include "InboxAppService.h"

InboxAppService::InboxAppService(const InboxDomainService& inboxDomainService)
	: m_inboxDomainService(inboxDomainService)
{
}

void InboxAppService::Notify(UserId user, std::string message)
{
	m_inboxDomainService.Notify(user, message);
}

std::vector<std::string> InboxAppService::Inbox(UserId user) const
{
	return m_inboxDomainService.Inbox(user);
}
