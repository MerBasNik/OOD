//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "User/Data/MockData.h"
#include "Birthday/Domain/Service/BirthdayDomainService.h"

const std::map<std::string, User>& MockUsers()
{
	static const std::map<std::string, User> users{
		{ "anna", { 1, "anna@gmail.com", "Анна" } },
		{ "boris", { 2, "boris@gmail.com", "Борис" } },
		{ "vera", { 3, "vera@gmail.com", "Вера" } }
	};
	return users;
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
