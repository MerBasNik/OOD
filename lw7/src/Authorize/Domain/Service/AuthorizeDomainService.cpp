//
// Created by Вадим Патрушев on 20.12.2026.
//

#include "Authorize/Domain/Service/AuthorizeDomainService.h"
#include <stdexcept>

AuthorizeDomainService::AuthorizeDomainService(AuthorizeRepositoryInterface& repository)
	: m_authorizeRepository(repository)
{
}

void AuthorizeDomainService::Login(const std::string& login, const std::string& password) const
{
	auto user = m_authorizeRepository.Authenticate(login, password);
	if (!user)
	{
		throw std::invalid_argument("неверный логин или пароль");
	}
	m_authorizeRepository.SetUser(user);
}

User AuthorizeDomainService::GetCurrent() const
{
	auto user = m_authorizeRepository.GetCurrent();
	if (!user)
	{
		throw std::runtime_error("Сначала войдите в аккаунт");
	}
	return *user;
}

std::string AuthorizeDomainService::ConfirmedEmail() const
{
	const auto user = GetCurrent();
	if (!user.m_confirmedEmail)
	{
		throw std::runtime_error("Сначала подтвердите свой адрес электронной почты.");
	}
	return *user.m_confirmedEmail;
}

void AuthorizeDomainService::Logout() const
{
	m_authorizeRepository.SetUser(std::nullopt);
}
