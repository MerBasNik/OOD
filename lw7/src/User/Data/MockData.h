//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_MOCKDATA_H
#define OOD_MOCKDATA_H

#include "Birthday/Domain/Service/BirthdayDomainService.h"
#include "User/Domain/Types/User.h"
#include <map>
#include <string>

const std::map<std::string, User>& MockUsers();
void LoadMockBirthdays(const BirthdayDomainService& birthdays);

#endif // OOD_MOCKDATA_H
