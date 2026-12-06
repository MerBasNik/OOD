//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_SESSIONSERVICE_H
#define OOD_SESSIONSERVICE_H

#include "../../Domain/Repository/SessionRepositoryInterface.h"
#include <map>
#include <string>

class SessionService
{
public:
	SessionService(SessionRepositoryInterface& session, const std::map<std::string, Account>& accounts);
	void SwitchUser(const std::string& name) const;
	std::string ConfirmedEmail() const;

private:
	SessionRepositoryInterface& m_session;
	const std::map<std::string, Account>& m_accounts;
};

#endif // OOD_SESSIONSERVICE_H
