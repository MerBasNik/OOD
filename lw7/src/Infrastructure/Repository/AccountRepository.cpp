//
// Created by Вадим Патрушев on 13.12.2026.
//

#include "AccountRepository.h"

AccountRepository::AccountRepository(std::map<std::string, Account> accounts)
	: m_accounts(std::move(accounts))
{
}

std::optional<Account> AccountRepository::Find(const std::string& login) const
{
	auto it = m_accounts.find(login);
	if (it == m_accounts.end())
	{
		return std::nullopt;
	}
	return it->second;
}

void AccountRepository::Notify(const UserId user, std::string message)
{
	m_inbox[user].push_back(std::move(message));
}

std::vector<std::string> AccountRepository::Inbox(UserId user) const
{
	auto it = m_inbox.find(user);
	if (it == m_inbox.end())
	{
		return {};
	}
	return it->second;
}