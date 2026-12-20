//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_ACCOUNTREPOSITORY_H
#define OOD_ACCOUNTREPOSITORY_H

#include "User/Domain/Types/User.h"
#include "Account/Domain/Repository/AccountRepositoryInterface.h"

class AccountRepository : public AccountRepositoryInterface
{
public:
	void SetUser(std::optional<User> user) override;
	std::optional<User> GetCurrent() const override;

private:
	std::optional<User> m_user;
};

#endif // OOD_ACCOUNTREPOSITORY_H
