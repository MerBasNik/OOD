//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_AUTHORIZEREPOSITORY_H
#define OOD_AUTHORIZEREPOSITORY_H

#include "Authorize/Domain/Repository/AuthorizeRepositoryInterface.h"
#include "User/Domain/Repository/UserRepositoryInterface.h"
#include <map>

class AuthorizeRepository : public AuthorizeRepositoryInterface
{
public:
	AuthorizeRepository(const UserRepositoryInterface& users, std::map<std::string, std::string> passwords);
	std::optional<User> Authenticate(const std::string& login, const std::string& password) const override;
	void SetUser(std::optional<User> user) override;
	std::optional<User> GetCurrent() const override;

private:
	const UserRepositoryInterface& m_users;
	std::map<std::string, std::string> m_passwords;
	std::optional<User> m_currentUser;
};

#endif // OOD_AUTHORIZEREPOSITORY_H
