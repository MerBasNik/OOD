//
// Created by Вадим Патрушев on 20.12.2026.
//

#include "InboxDomainService.h"

InboxDomainService::InboxDomainService(InboxRepositoryInterface& inboxRepository)
	: m_inboxRepository(inboxRepository)
{
}

void InboxDomainService::Notify(const UserId user, const std::string &message) const
{
	m_inboxRepository.Notify(user, message);
}

std::vector<std::string> InboxDomainService::Inbox(const UserId user) const
{
	return m_inboxRepository.Inbox(user);
}