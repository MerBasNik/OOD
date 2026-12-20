//
// Created by Вадим Патрушев on 12.12.2026.
//

#ifndef OOD_BIRTHDAYQUERYSERVICE_H
#define OOD_BIRTHDAYQUERYSERVICE_H

#include "Event/App/Data/BirthdayData.h"
#include "Event/Domain/Repository/BirthdayRepositoryInterface.h"
#include "Participation/Domain/Repository/ParticipationRepositoryInterface.h"
#include "Account/Domain/Repository/AccountRepositoryInterface.h"

class BirthdayQueryService
{
public:
	BirthdayQueryService(const ParticipationRepositoryInterface& participationRepository, const BirthdayRepositoryInterface& birthdayRepository, const AccountRepositoryInterface& accountRepository);
	std::vector<BirthdayData> GetVisibleBirthdays() const;
	std::vector<std::string> GetWishes(int id) const;

private:
	User GetCurrent() const;
	Birthday Require(int id) const;
	bool HasAccess(int id, UserId user) const;

	const ParticipationRepositoryInterface& m_participationsRepository;
	const BirthdayRepositoryInterface& m_birthdaysRepository;
	const AccountRepositoryInterface& m_accountRepository;
};

#endif
