//
// Created by Вадим Патрушев on 20.12.2026.
//

#include "InboxAppService.h"

InboxAppService::InboxAppService(const InboxDomainService& inboxDomainService, const AuthorizeAppService& authorizeAppService)
	: m_inboxDomainService(inboxDomainService)
	, m_authorizeAppService(authorizeAppService)
{
}

void InboxAppService::Notify(const UserId user, const std::string &message) const
{
	m_inboxDomainService.Notify(user, message);
}

std::vector<std::string> InboxAppService::Inbox() const
{
	return m_inboxDomainService.Inbox(m_authorizeAppService.GetCurrent().m_userId);
}
