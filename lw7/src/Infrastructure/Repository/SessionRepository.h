//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_SESSIONREPOSITORY_H
#define OOD_SESSIONREPOSITORY_H

#include "../../Domain/Types/Account.h"
#include "Domain/Repository/SessionRepositoryInterface.h"

class SessionRepository : public SessionRepositoryInterface
{
public:
	void SetAccount(std::optional<Account> account) override;
	std::optional<Account> GetCurrent() const override;

private:
	std::optional<Account> m_account;
};

#endif // OOD_SESSIONREPOSITORY_H
