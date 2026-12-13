//
// Created by Вадим Патрушев on 14.12.2026.
//

#include "AccountDomainService.h"

AccountDomainService::AccountDomainService(SessionRepositoryInterface& session, AccountRepositoryInterface& accounts)
	: m_session(session)
	, m_accounts(accounts)
{
}

Account AccountDomainService::Current() const
{
	auto account = m_session.GetCurrent();
	if (!account)
	{
		throw std::runtime_error("Сначала войдите в аккаунт");
	}
	return *account;
}

Account AccountDomainService::Resolve(const std::string& login) const
{
	auto account = m_accounts.Find(login);
	if (!account)
	{
		throw std::invalid_argument("Аккаунт не найден");
	}
	return *account;
}

void AccountDomainService::Login(const std::string& login, const std::string& password) const
{
	auto account = m_accounts.Authenticate(login, password);
	if (!account)
	{
		throw std::invalid_argument("Неверный логин или пароль");
	}
	m_session.SetAccount(account);
}

void AccountDomainService::Notify(UserId user, std::string message) const
{
	m_accounts.Notify(user, std::move(message));
}

std::vector<std::string> AccountDomainService::Inbox() const
{
	return m_accounts.Inbox(Current().m_userId);
}

void AccountDomainService::Logout() const
{
	m_session.SetAccount(std::nullopt);
}
