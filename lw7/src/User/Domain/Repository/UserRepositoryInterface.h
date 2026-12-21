//
// Created by Вадим Патрушев on 12.12.2026.
//

#ifndef OOD_USERREPOSITORYINTERFACE_H
#define OOD_USERREPOSITORYINTERFACE_H

#include "../Entity/User.h"
#include <optional>

class UserRepositoryInterface
{
public:
	virtual ~UserRepositoryInterface() = default;
	virtual std::optional<User> Find(const std::string& login) const = 0;
};

#endif // OOD_USERREPOSITORYINTERFACE_H
