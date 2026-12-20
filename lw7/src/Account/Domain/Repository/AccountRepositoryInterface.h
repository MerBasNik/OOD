//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_ACCOUNTREPOSITORYINTERFACE_H
#define OOD_ACCOUNTREPOSITORYINTERFACE_H

#include "User/Domain/Types/User.h"
#include "Account/Domain/Repository/AccountReadRepositoryInterface.h"

class AccountRepositoryInterface : public AccountReadRepositoryInterface
{
public:
	virtual void SetUser(std::optional<User> user) = 0;
};

#endif // OOD_ACCOUNTREPOSITORYINTERFACE_H
