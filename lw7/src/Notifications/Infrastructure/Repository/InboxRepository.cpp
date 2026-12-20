//
// Created by Вадим Патрушев on 20.12.2026.
//

#include "Notifications/Infrastructure/Repository/InboxRepository.h"
#include <utility>

void InboxRepository::Notify(const UserId user, std::string message)
{
	m_inbox[user].push_back(std::move(message));
}

std::vector<std::string> InboxRepository::Inbox(const UserId user) const
{
	auto it = m_inbox.find(user);
	if (it == m_inbox.end())
	{
		return {};
	}
	return it->second;
}
