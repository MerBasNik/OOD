//
// Created by Вадим Патрушев on 20.12.2026.
//

#include "Account/Domain/Service/AccountDomainService.h"
#include <stdexcept>

AccountDomainService::AccountDomainService(AccountRepositoryInterface& accountRepository)
	: m_accountRepository(accountRepository)
{
}

User AccountDomainService::GetCurrent() const
{
	auto user = m_accountRepository.GetCurrent();
	if (!user)
	{
		throw std::runtime_error("Сначала войдите в аккаунт");
	}
	return *user;
}

std::string AccountDomainService::ConfirmedEmail() const
{
	const auto user = GetCurrent();
	if (!user.m_confirmedEmail)
	{
		throw std::runtime_error("Сначала подтвердите свой адрес электронной почты.");
	}
	return *user.m_confirmedEmail;
}

void AccountDomainService::Login(const User& user) const
{
	m_accountRepository.SetUser(user);
}

void AccountDomainService::Logout() const
{
	m_accountRepository.SetUser(std::nullopt);
}
