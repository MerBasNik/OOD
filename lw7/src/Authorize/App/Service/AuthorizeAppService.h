//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_AUTHORIZEAPPSERVICE_H
#define OOD_AUTHORIZEAPPSERVICE_H

#include "Authorize/Domain/Service/AuthorizeDomainService.h"

class AuthorizeAppService
{
public:
	explicit AuthorizeAppService(const AuthorizeDomainService& authorizeDomainService);
	void Login(const std::string& login, const std::string& password) const;
	void Logout() const;
	User GetCurrent() const;
	std::string ConfirmedEmail() const;

private:
	const AuthorizeDomainService& m_authorizeDomainService;
};

#endif // OOD_AUTHORIZEAPPSERVICE_H
