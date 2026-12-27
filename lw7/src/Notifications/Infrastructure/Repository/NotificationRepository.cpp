//
// Created by Вадим Патрушев on 20.12.2026.
//

#include "Notifications/Infrastructure/Repository/NotificationRepository.h"
#include <utility>

void NotificationRepository::Notify(const RecipientId user, std::string message)
{
	m_inbox[user].push_back(std::move(message));
}

std::vector<std::string> NotificationRepository::Inbox(const RecipientId user) const
{
	auto it = m_inbox.find(user);
	if (it == m_inbox.end())
	{
		return {};
	}
	return it->second;
}
