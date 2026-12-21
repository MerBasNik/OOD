//
// Created by Вадим Патрушев on 20.12.2026.
//

#include "Controllers/BirthdayController.h"
#include "Controllers/CommandInput.h"
#include <iostream>
#include <utility>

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
		std::cout << "Доступных праздников пока нет" << std::endl;
	}
	for (const auto& birthday : birthdays)
	{
		std::cout << birthday.m_birthdayId << " - " << birthday.m_name << " " << birthday.m_date << std::endl;
	}
}

void BirthdayController::AddWish(std::istream& args) const
{
	const int id = ReadArgument<int>(args);
	std::string wish;
	std::getline(args >> std::ws, wish);
	m_service.AddWish(id, std::move(wish));
	std::cout << "Пожелание добавлено" << std::endl;
}

void BirthdayController::RemoveWish(std::istream& args) const
{
	const int id = ReadArgument<int>(args);
	const int number = ReadArgument<int>(args);
	std::string extra;
	if (args >> extra)
	{
		throw std::invalid_argument("Укажите номер праздника и номер пожелания");
	}
	m_service.RemoveWish(id, number);
	std::cout << "Пожелание удалено" << std::endl;
}

void BirthdayController::ShowWishes(std::istream& args) const
{
	const auto wishes = m_queryService.GetWishes(ReadArgument<int>(args));
	if (wishes.empty())
	{
		std::cout << "Список пожеланий пуст" << std::endl;
	}
	for (std::size_t i = 0; i < wishes.size(); ++i)
	{
		std::cout << i + 1 << ". " << wishes[i] << std::endl;
	}
}
