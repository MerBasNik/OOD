//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_SESSIONREPOSITORYINTERFACE_H
#define OOD_SESSIONREPOSITORYINTERFACE_H

#include "../../Domain/Types/User.h"
#include "SessionReadRepositoryInterface.h"

class SessionRepositoryInterface : public SessionReadRepositoryInterface
{
public:
	virtual void SetUser(std::optional<User> user) = 0;
};

#endif // OOD_SESSIONREPOSITORYINTERFACE_H
