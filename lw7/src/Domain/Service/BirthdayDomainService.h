//
// Created by Вадим Патрушев on 12.12.2026.
//

#ifndef OOD_BIRTHDAYDOMAINSERVICE_H
#define OOD_BIRTHDAYDOMAINSERVICE_H

#include "Domain/Repository/EventRepositoryInterface.h"

class BirthdayDomainService
{
public:
	BirthdayDomainService(EventRepositoryInterface& events);
	Birthday Require(int id) const;
	void Add(const Birthday& event) const;
	void Save(const Birthday& event) const;
	std::vector<Birthday> All() const;

private:
	EventRepositoryInterface& m_events;
};

#endif // OOD_BIRTHDAYDOMAINSERVICE_H
