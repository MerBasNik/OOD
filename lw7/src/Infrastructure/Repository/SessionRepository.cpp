//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "./SessionRepository.h"
#include <stdexcept>
#include <utility>

void SessionRepository::SetAccount(std::optional<Account> account)
{
	m_account = std::move(account);
}

Account SessionRepository::GetCurrent() const
{
	if (!m_account)
	{
		throw std::runtime_error("Сначала войдите в аккаунт");
	}
	return *m_account;
}
