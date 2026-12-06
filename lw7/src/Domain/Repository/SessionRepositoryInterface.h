//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_SESSIONREPOSITORYINTERFACE_H
#define OOD_SESSIONREPOSITORYINTERFACE_H

#include "SessionReadRepositoryInterface.h"
#include "../../Domain/Types/Account.h"

class SessionRepositoryInterface : public SessionReadRepositoryInterface
{
public:
	virtual void SetAccount(std::optional<Account> account) = 0;
};

#endif // OOD_SESSIONREPOSITORYINTERFACE_H
