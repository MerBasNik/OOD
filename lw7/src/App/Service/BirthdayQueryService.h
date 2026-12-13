//
// Created by Вадим Патрушев on 12.12.2026.
//

#ifndef OOD_BIRTHDAYQUERYSERVICE_H
#define OOD_BIRTHDAYQUERYSERVICE_H

#include "Domain/Service/AccountDomainService.h"
#include "Domain/Service/BirthdayDomainService.h"
#include "Domain/Service/ParticipationDomainService.h"
#include "App/Data/BirthdayData.h"

class BirthdayQueryService
{
public:
	BirthdayQueryService(const AccountDomainService& account, const BirthdayDomainService& birthday, const ParticipationDomainService& participation);
	std::vector<BirthdayData> GetVisibleBirthdays() const;
	std::vector<std::string> GetWishes(int id) const;

private:
	const AccountDomainService& m_account;
	const BirthdayDomainService& m_birthday;
	const ParticipationDomainService& m_participation;
};

#endif
