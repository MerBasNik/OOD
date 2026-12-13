//
// Created by Вадим Патрушев on 13.12.2026.
//

#include "AccountRepository.h"
#include <utility>

AccountRepository::AccountRepository(std::map<std::string, Account> accounts, std::map<std::string, std::string> passwords)
	: m_passwords(std::move(passwords))
	, m_accounts(std::move(accounts))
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

std::optional<Account> AccountRepository::Authenticate(const std::string& login, const std::string& password) const
{
	auto found = m_passwords.find(login);
	if (found == m_passwords.end() || found->second != password)
	{
		return std::nullopt;
	}
	return Find(login);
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