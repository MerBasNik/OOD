//
// Created by Вадим Патрушев on 12.12.2026.
//

#ifndef OOD_ACCOUNTREPOSITORY_H
#define OOD_ACCOUNTREPOSITORY_H

#include "Domain/Repository/AccountRepositoryInterface.h"
#include <map>

class AccountRepository : public AccountRepositoryInterface
{
public:
	explicit AccountRepository(std::map<std::string, Account> accounts, std::map<std::string, std::string> passwords = {});
	std::optional<Account> Authenticate(const std::string& login, const std::string& password) const override;
	std::optional<Account> Find(const std::string& login) const override;
	void Notify(UserId user, std::string message) override;
	std::vector<std::string> Inbox(UserId user) const override;

private:
	std::map<std::string, std::string> m_passwords;
	std::map<std::string, Account> m_accounts;
	std::map<UserId, std::vector<std::string>> m_inbox;
};

#endif // OOD_ACCOUNTREPOSITORY_H
