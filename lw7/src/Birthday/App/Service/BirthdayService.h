//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_BIRTHDAYSERVICE_H
#define OOD_BIRTHDAYSERVICE_H

#include "Birthday/App/Input/CreateBirthdayInput.h"
#include "Birthday/Domain/Service/BirthdayDomainService.h"
#include "Authorize/App/Service/AuthorizeAppService.h"
#include "User/App/Service/UserAppService.h"
#include "Notifications/App/Service/InboxAppService.h"

class BirthdayService
{
public:
	BirthdayService(
		const UserAppService& userAppService,
		const AuthorizeAppService& authorizeAppService,
		const BirthdayDomainService& birthdayService,
		InboxAppService& inboxService
	);
	void Create(const CreateBirthdayInput& input) const;
	void CreateFor(const std::string& login, const std::string& name) const;
	void SetDate(int id, const std::string& date) const;
	void Rename(int id, std::string name) const;
	void SetWishes(int id, std::vector<std::string> wishes) const;
	void AddWish(int id, std::string wish) const;
	void RemoveWish(int id, int number) const;

private:
	const UserAppService& m_userAppService;
	const AuthorizeAppService& m_authorizeAppService;
	const BirthdayDomainService& m_birthdayService;
	InboxAppService& m_inboxService;
};

#endif
