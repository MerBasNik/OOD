//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_EVENTSERVICE_H
#define OOD_EVENTSERVICE_H

#include "Domain/Service/AccountDomainService.h"
#include "Domain/Service/BirthdayDomainService.h"
#include "App/Input/CreateEventInput.h"

class EventService
{
public:
	EventService(const AccountDomainService& accountService, const BirthdayDomainService& birthdayService);
	void Create(const CreateEventInput& input) const;
	void CreateFor(int id, const std::string& login, const std::string& name) const;
	void SetDate(int id, const std::string& date) const;
	void Rename(int id, std::string name) const;
	void SetWishes(int id, std::vector<std::string> wishes) const;

private:
	const AccountDomainService& m_accountService;
	const BirthdayDomainService& m_birthdayService;
};

#endif
