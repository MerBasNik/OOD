//
// Created by Вадим Патрушев on 20.12.2026.
//

#include "User/App/Service/UserAppService.h"

UserAppService::UserAppService(const UserDomainService& userDomainService)
	: m_userDomainService(userDomainService)
{
}

User UserAppService::Resolve(const std::string& login) const
{
	return m_userDomainService.Resolve(login);
}

User UserAppService::Authenticate(const std::string& login, const std::string& password) const
{
	return m_userDomainService.Authenticate(login, password);
}
