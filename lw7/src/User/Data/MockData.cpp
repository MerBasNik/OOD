//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "User/Data/MockData.h"
#include "Event/Domain/Service/BirthdayDomainService.h"

const std::map<std::string, User>& MockUsers()
{
	static const std::map<std::string, User> users{
		{ "anna", { 1, "anna@example.com", "Анна" } },
		{ "boris", { 2, "boris@example.com", "Борис" } },
		{ "vera", { 3, "vera@example.com", "Вера" } }
	};
	return users;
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
	Birthday anna(MockUsers().at("anna").m_userId, "Праздник Анны");
	anna.SetWishes(anna.GetBirthdayBoyId(), { "Атлас" });
	birthdays.Add(anna);
	Birthday boris(MockUsers().at("boris").m_userId, "Праздник Бориса");
	boris.SetWishes(boris.GetBirthdayBoyId(), { "Велосипед" });
	birthdays.Add(boris);
}
