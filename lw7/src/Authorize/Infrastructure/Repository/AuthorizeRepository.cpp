//
// Created by Вадим Патрушев on 20.12.2026.
//

#include "Authorize/Infrastructure/Repository/AuthorizeRepository.h"
#include <utility>

AuthorizeRepository::AuthorizeRepository(const UserRepositoryInterface& users, std::map<std::string, std::string> passwords)
	: m_users(users)
	, m_passwords(std::move(passwords))
{
}

std::optional<User> AuthorizeRepository::Authenticate(const std::string& login, const std::string& password) const
{
	const auto found = m_passwords.find(login);
	if (found == m_passwords.end() || found->second != password)
	{
		return std::nullopt;
	}
	return m_users.Find(login);
}

void AuthorizeRepository::SetUser(std::optional<User> user)
{
	m_currentUser = std::move(user);
}

std::optional<User> AuthorizeRepository::GetCurrent() const
{
	return m_currentUser;
}
