//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_AUTHORIZEREADREPOSITORYINTERFACE_H
#define OOD_AUTHORIZEREADREPOSITORYINTERFACE_H

#include "User/Domain/Types/User.h"

class AuthorizeReadRepositoryInterface
{
public:
	virtual ~AuthorizeReadRepositoryInterface() = default;
	virtual std::optional<User> GetCurrent() const = 0;
};

#endif // OOD_AUTHORIZEREADREPOSITORYINTERFACE_H
