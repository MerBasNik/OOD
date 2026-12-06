//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "SessionService.h"
#include <stdexcept>

SessionService::SessionService(SessionRepositoryInterface& session, const std::map<std::string, Account>& accounts)
	: m_session(session)
	, m_accounts(accounts)
{
}

void SessionService::SwitchUser(const std::string& name) const
{
	const auto found = m_accounts.find(name);
	if (found == m_accounts.end())
	{
		throw std::invalid_argument("Выберите anna, boris или vera.");
	}
	m_session.SetAccount(found->second);
}

std::string SessionService::ConfirmedEmail() const
{
	auto account = m_session.GetCurrent();
	if (!account.m_confirmedEmail)
	{
		throw std::runtime_error("Сначала подтвердите свой адрес электронной почты.");
	}
	return *account.m_confirmedEmail;
}
