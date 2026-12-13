//
// Created by Вадим Патрушев on 12.12.2026.
//

#ifndef OOD_ACCOUNTDOMAINSERVICE_H
#define OOD_ACCOUNTDOMAINSERVICE_H

#include "Domain/Repository/SessionRepositoryInterface.h"
#include "Domain/Repository/AccountRepositoryInterface.h"

class AccountDomainService
{
public:
	AccountDomainService(SessionRepositoryInterface& session, AccountRepositoryInterface& accounts);
	Account Current() const;
	Account Resolve(const std::string& login) const;
	void Logout() const;
	void Login(const std::string& login, const std::string& password) const;
	void Notify(UserId user, std::string message) const;
	std::vector<std::string> Inbox() const;

private:
	SessionRepositoryInterface& m_session;
	AccountRepositoryInterface& m_accounts;
};

#endif // OOD_ACCOUNTDOMAINSERVICE_H
