//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_MOCKDATA_H
#define OOD_MOCKDATA_H

#include "Service/BirthdayDomainService.h"
#include "Types/Account.h"
#include <map>
#include <string>

std::map<std::string, std::string> MockPasswords();
const std::map<std::string, Account>& MockAccounts();
void LoadMockBirthdays(const BirthdayDomainService& birthdays);

#endif // OOD_MOCKDATA_H
