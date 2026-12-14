//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_SESSIONREADREPOSITORYINTERFACE_H
#define OOD_SESSIONREADREPOSITORYINTERFACE_H

#include "../../Domain/Types/User.h"

class SessionReadRepositoryInterface
{
public:
	virtual ~SessionReadRepositoryInterface() = default;
	virtual std::optional<User> GetCurrent() const = 0;
};

#endif // OOD_SESSIONREADREPOSITORYINTERFACE_H
