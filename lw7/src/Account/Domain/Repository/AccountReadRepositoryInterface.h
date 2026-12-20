//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_ACCOUNTREADREPOSITORYINTERFACE_H
#define OOD_ACCOUNTREADREPOSITORYINTERFACE_H

#include "User/Domain/Types/User.h"

class AccountReadRepositoryInterface
{
public:
	virtual ~AccountReadRepositoryInterface() = default;
	virtual std::optional<User> GetCurrent() const = 0;
};

#endif // OOD_ACCOUNTREADREPOSITORYINTERFACE_H
