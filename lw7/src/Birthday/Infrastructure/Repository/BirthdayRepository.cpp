//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Birthday/Infrastructure/Repository/BirthdayRepository.h"
#include "Birthday/Domain/Entity/Birthday.h"

std::optional<Birthday> BirthdayRepository::GetById(const int birthdayId) const
{
	auto found = m_birthdays.find(birthdayId);
	if (found == m_birthdays.end())
	{
		return std::nullopt;
	}
	return found->second;
}

bool BirthdayRepository::Add(const Birthday& birthday)
{
	const auto result = m_birthdays.insert({ birthday.GetId(), birthday });
	if (!result.second)
	{
		return false;
	}
	return true;
}

void BirthdayRepository::Save(const Birthday& birthday)
{
	const int birthdayId = birthday.GetId();
	auto found = m_birthdays.find(birthdayId);
	if (found == m_birthdays.end())
	{
		m_birthdays.insert({ birthdayId, birthday });
	}
	else
	{
		found->second = birthday;
	}
}

std::vector<Birthday> BirthdayRepository::GetAll() const
{
	std::vector<Birthday> birthdays;
	birthdays.reserve(m_birthdays.size());
	for (const auto& entry : m_birthdays)
	{
		birthdays.push_back(entry.second);
	}
	return birthdays;
}
