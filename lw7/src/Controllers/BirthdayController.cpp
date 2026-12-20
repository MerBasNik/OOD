//
// Created by Вадим Патрушев on 20.12.2026.
//

#include "Controllers/BirthdayController.h"
#include "Controllers/CommandInput.h"
#include <iostream>

BirthdayController::BirthdayController(const BirthdayService& service, const BirthdayQueryService& queryService)
	: m_service(service)
	, m_queryService(queryService)
{
}

void BirthdayController::Create(std::istream& args) const
{
	const auto login = ReadArgument<std::string>(args);
	std::string name;
	if (!std::getline(args >> std::ws, name))
	{
		throw std::invalid_argument("Проверьте аргументы команды");
	}
	m_service.CreateFor(login, name);
}

void BirthdayController::SetDate(std::istream& args) const
{
	const int id = ReadArgument<int>(args);
	m_service.SetDate(id, ReadArgument<std::string>(args));
}

void BirthdayController::ListBirthdays() const
{
	const auto birthdays = m_queryService.GetVisibleBirthdays();
	if (birthdays.empty())
	{
		std::cout << "Доступных праздников пока нет\n";
	}
	for (const auto& birthday : birthdays)
	{
		std::cout << birthday.m_birthdayId << " - " << birthday.m_name << " " << birthday.m_date << std::endl;
	}
}

void BirthdayController::ShowWishes(std::istream& args) const
{
	for (const auto& wish : m_queryService.GetWishes(ReadArgument<int>(args)))
	{
		std::cout << wish << std::endl;
	}
}
