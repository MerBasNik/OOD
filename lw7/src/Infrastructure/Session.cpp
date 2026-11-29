//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Session.h"
#include <stdexcept>

#include <utility>

void Session::SetAccount(std::optional<Account> account)
{
	m_account = std::move(account);
}

Account Session::Current() const
{
	if (!m_account)
	{
		throw std::runtime_error("Сначала войдите в аккаунт");
	}
	return *m_account;
}
