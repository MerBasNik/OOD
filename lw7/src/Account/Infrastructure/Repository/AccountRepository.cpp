//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Account/Infrastructure/Repository/AccountRepository.h"
#include <utility>

void AccountRepository::SetUser(std::optional<User> user)
{
	m_user = std::move(user);
}

std::optional<User> AccountRepository::GetCurrent() const
{
	return m_user;
}
