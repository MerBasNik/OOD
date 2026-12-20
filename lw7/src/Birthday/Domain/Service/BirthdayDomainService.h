//
// Created by Вадим Патрушев on 12.12.2026.
//

#ifndef OOD_BIRTHDAYDOMAINSERVICE_H
#define OOD_BIRTHDAYDOMAINSERVICE_H

#include "Birthday/Domain/Repository/BirthdayRepositoryInterface.h"

class BirthdayDomainService
{
public:
	BirthdayDomainService(BirthdayRepositoryInterface& birthdays);
	Birthday Require(int id) const;
	void Add(const Birthday& birthday) const;
	void Save(const Birthday& birthday) const;
	std::vector<Birthday> GetAll() const;

private:
	BirthdayRepositoryInterface& m_birthdaysRepository;
};

#endif // OOD_BIRTHDAYDOMAINSERVICE_H
