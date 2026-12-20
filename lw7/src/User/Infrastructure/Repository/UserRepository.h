//
// Created by Вадим Патрушев on 12.12.2026.
//

#ifndef OOD_USERREPOSITORY_H
#define OOD_USERREPOSITORY_H

#include "User/Domain/Repository/UserRepositoryInterface.h"
#include <map>

class UserRepository : public UserRepositoryInterface
{
public:
	explicit UserRepository(std::map<std::string, User> users, std::map<std::string, std::string> passwords = {});
	std::optional<User> Authenticate(const std::string& login, const std::string& password) const override;
	std::optional<User> Find(const std::string& login) const override;

private:
	std::map<std::string, std::string> m_passwords;
	std::map<std::string, User> m_users;
};

#endif // OOD_USERREPOSITORY_H
