//
// Created by Вадим Патрушев on 12.12.2026.
//

#ifndef OOD_USERREPOSITORYINTERFACE_H
#define OOD_USERREPOSITORYINTERFACE_H

#include "Domain/Types/User.h"
#include <vector>

class UserRepositoryInterface
{
public:
	virtual ~UserRepositoryInterface() = default;
	virtual std::optional<User> Authenticate(const std::string& login, const std::string& password) const = 0;
	virtual std::optional<User> Find(const std::string& login) const = 0;
	virtual void Notify(UserId user, std::string message) = 0;
	virtual std::vector<std::string> Inbox(UserId user) const = 0;
};

#endif // OOD_USERREPOSITORYINTERFACE_H
