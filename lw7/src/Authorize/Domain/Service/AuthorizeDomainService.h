//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_AUTHORIZEDOMAINSERVICE_H
#define OOD_AUTHORIZEDOMAINSERVICE_H

#include "Authorize/Domain/Repository/AuthorizeRepositoryInterface.h"

class AuthorizeDomainService
{
public:
	explicit AuthorizeDomainService(AuthorizeRepositoryInterface& repository);
	void Login(const std::string& login, const std::string& password) const;
	void Logout() const;
	User GetCurrent() const;
	std::string ConfirmedEmail() const;

private:
	AuthorizeRepositoryInterface& m_authorizeRepository;
};

#endif // OOD_AUTHORIZEDOMAINSERVICE_H
