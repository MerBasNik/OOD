//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "./SessionRepository.h"
#include <utility>

void SessionRepository::SetUser(std::optional<User> user)
{
	m_user = std::move(user);
}

std::optional<User> SessionRepository::GetCurrent() const
{
	return m_user;
}
