//
// Created by Вадим Патрушев on 12.12.2026.
//

#ifndef OOD_EVENTQUERYSERVICE_H
#define OOD_EVENTQUERYSERVICE_H

#include "Domain/Service/AccountDomainService.h"
#include "Domain/Service/BirthdayDomainService.h"
#include "Domain/Service/ParticipationDomainService.h"
#include "App/Data/EventData.h"

class EventQueryService
{
public:
	EventQueryService(const AccountDomainService& account, const BirthdayDomainService& birthday, const ParticipationDomainService& participation);
	std::vector<EventData> GetVisibleEvents() const;
	std::vector<std::string> GetWishes(int id) const;

private:
	const AccountDomainService& m_account;
	const BirthdayDomainService& m_birthday;
	const ParticipationDomainService& m_participation;
};

#endif
