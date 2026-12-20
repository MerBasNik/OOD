//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_ACCOUNTDOMAINSERVICE_H
#define OOD_ACCOUNTDOMAINSERVICE_H

#include "Account/Domain/Repository/AccountRepositoryInterface.h"

class AccountDomainService
{
public:
	explicit AccountDomainService(AccountRepositoryInterface& accountRepository);
	User GetCurrent() const;
	std::string ConfirmedEmail() const;
	void Login(const User& user) const;
	void Logout() const;

private:
	AccountRepositoryInterface& m_accountRepository;
};

#endif // OOD_ACCOUNTDOMAINSERVICE_H
