//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_SESSIONSERVICE_H
#define OOD_SESSIONSERVICE_H

#include "Domain/Service/UserService.h"

class SessionService
{
public:
	SessionService(const UserService& userService);
	User Resolve(const std::string& name) const;
	std::vector<std::string> Inbox() const;
	void Logout() const;
	void Login(const std::string& name, const std::string& password) const;
	std::string ConfirmedEmail() const;

private:
	const UserService& m_userService;
};

#endif
