//
// Created by Вадим Патрушев on 20.12.2026.
//

#include "Authorize/App/Service/AuthorizeAppService.h"

AuthorizeAppService::AuthorizeAppService(const AuthorizeDomainService& authorizeDomainService)
	: m_authorizeDomainService(authorizeDomainService)
{
}

void AuthorizeAppService::Login(const std::string& login, const std::string& password) const
{
	m_authorizeDomainService.Login(login, password);
}

void AuthorizeAppService::Logout() const
{
	m_authorizeDomainService.Logout();
}

User AuthorizeAppService::GetCurrent() const
{
	return m_authorizeDomainService.GetCurrent();
}

std::string AuthorizeAppService::ConfirmedEmail() const
{
	return m_authorizeDomainService.ConfirmedEmail();
}
