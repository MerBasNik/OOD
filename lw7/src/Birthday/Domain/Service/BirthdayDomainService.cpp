//
// Created by Вадим Патрушев on 14.12.2026.
//

#include "Birthday/Domain/Service/BirthdayDomainService.h"

BirthdayDomainService::BirthdayDomainService(BirthdayRepositoryInterface& birthdays)
	: m_birthdaysRepository(birthdays)
{
}

Birthday BirthdayDomainService::Require(const int id) const
{
	auto birthday = m_birthdaysRepository.GetById(id);
	if (!birthday)
	{
		throw std::runtime_error("Праздник с таким номером не найден");
	}
	return *birthday;
}

void BirthdayDomainService::Add(const Birthday& birthday) const
{
	if (!m_birthdaysRepository.Add(birthday))
	{
		throw std::runtime_error("Праздник с таким номером уже существует");
	}
}

void BirthdayDomainService::Save(const Birthday& birthday) const
{
	m_birthdaysRepository.Save(birthday);
}

std::vector<Birthday> BirthdayDomainService::GetAll() const
{
	return m_birthdaysRepository.GetAll();
}
