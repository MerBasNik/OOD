//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_SESSION_H
#define OOD_SESSION_H

#include "../../Domain/Types/Account.h"
#include "Domain/Repository/SessionRepositoryInterface.h"

class SessionRepository : public SessionRepositoryInterface
{
public:
	void SetAccount(std::optional<Account> account) override;
	Account GetCurrent() const override;

private:
	std::optional<Account> m_account;
};

#endif // OOD_SESSION_H
