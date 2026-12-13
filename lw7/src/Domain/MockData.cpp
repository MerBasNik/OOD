//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "MockData.h"
#include "Service/BirthdayDomainService.h"
#include "../App/Service/BirthdayService.h"
#include "../App/Service/SessionService.h"

const std::map<std::string, Account>& MockAccounts()
{
	static const std::map<std::string, Account> accounts{
		{ "anna", { 1, "anna@example.com" } },
		{ "boris", { 2, "boris@example.com" } },
		{ "vera", { 3, "vera@example.com" } }
	};
	return accounts;
}

std::map<std::string, std::string> MockPasswords()
{
	return {
		{ "anna", "anna" },
		{ "boris", "boris" },
		{ "vera", "vera" },
	};
}

void LoadMockBirthdays(const BirthdayDomainService& birthdays)
{
	Birthday boris(2, MockAccounts().at("boris").m_userId, "Праздник Бориса");
	boris.SetWishes(boris.GetOwnerId(), { "Велосипед" });
	birthdays.Add(boris);
	Birthday anna(1, MockAccounts().at("anna").m_userId, "Праздник Анны");
	anna.SetWishes(anna.GetOwnerId(), { "Атлас" });
	birthdays.Add(anna);
}
