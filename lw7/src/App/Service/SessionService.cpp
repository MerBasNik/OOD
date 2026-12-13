//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "SessionService.h"
#include <stdexcept>

SessionService::SessionService(const AccountDomainService& accountService)
	: m_accountService(accountService)
{
}

void SessionService::Login(const std::string& name, const std::string& password) const
{
	m_accountService.Login(name, password);
}

Account SessionService::Resolve(const std::string& name) const
{
	return m_accountService.Resolve(name);
}

std::string SessionService::ConfirmedEmail() const
{
	const auto account = m_accountService.Current();
	if (!account.m_confirmedEmail)
	{
		throw std::runtime_error("Сначала подтвердите свой адрес электронной почты.");
	}
	return *account.m_confirmedEmail;
}

std::vector<std::string> SessionService::Inbox() const
{
	return m_accountService.Inbox();
}

void SessionService::Logout() const
{
	m_accountService.Logout();
}
