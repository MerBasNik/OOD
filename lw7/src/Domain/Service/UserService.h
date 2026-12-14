//
// Created by Вадим Патрушев on 12.12.2026.
//

#ifndef OOD_USERSERVICE_H
#define OOD_USERSERVICE_H

#include "Domain/Repository/SessionRepositoryInterface.h"
#include "Domain/Repository/UserRepositoryInterface.h"

class UserService
{
public:
	UserService(SessionRepositoryInterface& session, UserRepositoryInterface& users);
	User GetCurrent() const;
	User Resolve(const std::string& login) const;
	void Logout() const;
	void Login(const std::string& login, const std::string& password) const;
	void Notify(UserId user, std::string message) const;
	std::vector<std::string> Inbox() const;

private:
	SessionRepositoryInterface& m_sessionRepository;
	UserRepositoryInterface& m_usersRepository;
};

#endif // OOD_USERSERVICE_H
