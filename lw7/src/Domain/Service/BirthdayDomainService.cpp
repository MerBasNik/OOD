//
// Created by Вадим Патрушев on 14.12.2026.
//

#include "BirthdayDomainService.h"

BirthdayDomainService::BirthdayDomainService(BirthdayRepositoryInterface& birthdays)
		: m_birthdays(birthdays)
{
}

Birthday BirthdayDomainService::Require(const int id) const
{
	auto birthday = m_birthdays.GetById(id);
	if (!birthday)
	{
		throw std::runtime_error("Праздник с таким номером не найден");
	}
	return *birthday;
}

void BirthdayDomainService::Add(const Birthday& birthday) const
{
	if (!m_birthdays.Add(birthday))
	{
		throw std::runtime_error("Праздник с таким номером уже существует");
	}
}

void BirthdayDomainService::Save(const Birthday& birthday) const
{
	m_birthdays.Save(birthday);
}

std::vector<Birthday> BirthdayDomainService::All() const
{
	return m_birthdays.GetAll();
}
