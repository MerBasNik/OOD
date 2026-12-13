//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_SESSIONSERVICE_H
#define OOD_SESSIONSERVICE_H

#include "../../Domain/Repository/SessionRepositoryInterface.h"
#include "Domain/Entity/Birthday.h"
#include "Domain/Repository/AccountRepositoryInterface.h"
#include <string>

class SessionService
{
public:
	SessionService(SessionRepositoryInterface& session, const AccountRepositoryInterface& accounts);
	Account Resolve(const std::string& name) const;
	std::vector<std::string> Inbox() const;
	void SwitchUser(const std::string& name) const;
	std::string ConfirmedEmail() const;

private:
	Account VerifyAccount(const std::optional<Account> &account) const;
	Birthday VerifyEvent(const std::optional<Birthday> &event) const;

	SessionRepositoryInterface& m_session;
	const AccountRepositoryInterface& m_accounts;
};

#endif // OOD_SESSIONSERVICE_H
