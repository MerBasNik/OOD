//
// Created by Вадим Патрушев on 12.12.2026.
//

#ifndef OOD_USERDOMAINSERVICE_H
#define OOD_USERDOMAINSERVICE_H

#include "User/Domain/Repository/UserRepositoryInterface.h"

class UserDomainService
{
public:
	explicit UserDomainService(UserRepositoryInterface& users);
	User Resolve(const std::string& login) const;
	User Authenticate(const std::string& login, const std::string& password) const;

private:
	UserRepositoryInterface& m_usersRepository;
};

#endif // OOD_USERDOMAINSERVICE_H
