//
// Created by Вадим Патрушев on 12.12.2026.
//

#ifndef OOD_ACCOUNTREPOSITORYINTERFACE_H
#define OOD_ACCOUNTREPOSITORYINTERFACE_H

#include "Domain/Types/Account.h"
#include <vector>

class AccountRepositoryInterface
{
public:
	virtual ~AccountRepositoryInterface() = default;
	virtual std::optional<Account> Authenticate(const std::string& login, const std::string& password) const = 0;
	virtual std::optional<Account> Find(const std::string& login) const = 0;
	virtual void Notify(UserId user, std::string message) = 0;
	virtual std::vector<std::string> Inbox(UserId user) const = 0;
};

#endif // OOD_ACCOUNTREPOSITORYINTERFACE_H
