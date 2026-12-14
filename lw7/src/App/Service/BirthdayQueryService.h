//
// Created by Вадим Патрушев on 12.12.2026.
//

#ifndef OOD_BIRTHDAYQUERYSERVICE_H
#define OOD_BIRTHDAYQUERYSERVICE_H

#include "App/Data/BirthdayData.h"
#include "Domain/Service/BirthdayDomainService.h"
#include "Domain/Service/ParticipationDomainService.h"
#include "Domain/Service/UserService.h"

class BirthdayQueryService
{
public:
	BirthdayQueryService(const UserService& userService, const BirthdayDomainService& birthdayService, const ParticipationDomainService& participationService);
	std::vector<BirthdayData> GetVisibleBirthdays() const;
	std::vector<std::string> GetWishes(int id) const;

private:
	const UserService& m_userService;
	const BirthdayDomainService& m_birthdayService;
	const ParticipationDomainService& m_participationService;
};

#endif
