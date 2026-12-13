//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "./SessionRepository.h"
#include <utility>

void SessionRepository::SetAccount(std::optional<Account> account)
{
	m_account = std::move(account);
}

std::optional<Account> SessionRepository::GetCurrent() const
{
	return m_account;
}
