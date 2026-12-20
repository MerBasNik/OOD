//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_BIRTHDAYSERVICE_H
#define OOD_BIRTHDAYSERVICE_H

#include "Event/App/Input/CreateBirthdayInput.h"
#include "Event/Domain/Service/BirthdayDomainService.h"
#include "Account/App/Service/AccountService.h"
#include "Notifications/App/Service/InboxAppService.h"

class BirthdayService
{
public:
	BirthdayService(
		const AccountService& accountService,
		const BirthdayDomainService& birthdayService,
		InboxAppService& inboxService
	);
	void Create(const CreateBirthdayInput& input) const;
	void CreateFor(const std::string& login, const std::string& name) const;
	void SetDate(int id, const std::string& date) const;
	void Rename(int id, std::string name) const;
	void SetWishes(int id, std::vector<std::string> wishes) const;

private:
	const AccountService& m_accountService;
	const BirthdayDomainService& m_birthdayService;
	InboxAppService& m_inboxService;
};

#endif
