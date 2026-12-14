//
// Created by Вадим Патрушев on 13.12.2026.
//

#include "UserRepository.h"
#include <utility>

UserRepository::UserRepository(std::map<std::string, User> users, std::map<std::string, std::string> passwords)
	: m_passwords(std::move(passwords))
	, m_users(std::move(users))
{
}

std::optional<User> UserRepository::Find(const std::string& login) const
{
	auto it = m_users.find(login);
	if (it == m_users.end())
	{
		return std::nullopt;
	}
	return it->second;
}

std::optional<User> UserRepository::Authenticate(const std::string& login, const std::string& password) const
{
	auto found = m_passwords.find(login);
	if (found == m_passwords.end() || found->second != password)
	{
		return std::nullopt;
	}
	return Find(login);
}

void UserRepository::Notify(const UserId user, std::string message)
{
	m_inbox[user].push_back(std::move(message));
}

std::vector<std::string> UserRepository::Inbox(UserId user) const
{
	auto it = m_inbox.find(user);
	if (it == m_inbox.end())
	{
		return {};
	}
	return it->second;
}