//
// Created by Вадим Патрушев on 12.12.2026.
//

#ifndef OOD_IUSERREPOSITORY_H
#define OOD_IUSERREPOSITORY_H

#include "../Entity/User.h"
#include <optional>

class IUserRepository
{
public:
	virtual ~IUserRepository() = default;
	virtual std::optional<User> Find(const std::string& login) const = 0;
};

#endif // OOD_IUSERREPOSITORY_H
