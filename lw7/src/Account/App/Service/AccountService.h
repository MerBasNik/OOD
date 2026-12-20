//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_ACCOUNTSERVICE_H
#define OOD_ACCOUNTSERVICE_H

#include "Account/Domain/Service/AccountDomainService.h"
#include "User/App/Service/UserAppService.h"
#include "Notifications/App/Service/InboxAppService.h"

class AccountService
{
public:
	AccountService(
		const AccountDomainService& accountDomainService,
		const UserAppService& userAppService,
		const InboxAppService& inboxService
	);
	User GetCurrent() const;
	User Resolve(const std::string& name) const;
	std::vector<std::string> Inbox() const;
	void Logout() const;
	void Login(const std::string& name, const std::string& password) const;
	std::string ConfirmedEmail() const;

private:
	const AccountDomainService& m_accountDomainService;
	const UserAppService& m_userAppService;
	const InboxAppService& m_inboxService;
};

#endif  // OOD_ACCOUNTSERVICE_H
