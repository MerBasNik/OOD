//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_SESSIONSERVICE_H
#define OOD_SESSIONSERVICE_H

#include "../Infrastructure/Session.h"
#include <map>
#include <string>

class SessionService
{
public:
	SessionService(Session& session, const std::map<std::string, Account>& accounts);
	void SwitchUser(const std::string& name) const;
	std::string ConfirmedAddress() const;

private:
	Session& m_session;
	const std::map<std::string, Account>& m_accounts;
};

#endif // OOD_SESSIONSERVICE_H
