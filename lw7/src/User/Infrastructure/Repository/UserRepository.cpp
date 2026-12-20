//
// Created by Вадим Патрушев on 13.12.2026.
//

#include "User/Infrastructure/Repository/UserRepository.h"
#include <utility>

UserRepository::UserRepository(std::map<std::string, User> users)
	: m_users(std::move(users))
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
