//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_USERAPPSERVICE_H
#define OOD_USERAPPSERVICE_H

#include "User/Domain/Service/UserDomainService.h"

class UserAppService
{
public:
	explicit UserAppService(const UserDomainService& userDomainService);
	User Resolve(const std::string& login) const;
	User Authenticate(const std::string& login, const std::string& password) const;

private:
	const UserDomainService& m_userDomainService;
};

#endif // OOD_USERAPPSERVICE_H
