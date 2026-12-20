//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_AUTHORIZECONTROLLER_H
#define OOD_AUTHORIZECONTROLLER_H

#include "Authorize/App/Service/AuthorizeAppService.h"
#include <iosfwd>

class AuthorizeController
{
public:
	explicit AuthorizeController(const AuthorizeAppService& service);
	void Login(std::istream& args) const;
	void Logout() const;
	void GetCurrentUserName() const;

private:
	const AuthorizeAppService& m_service;
};

#endif // OOD_AUTHORIZECONTROLLER_H
