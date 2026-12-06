//
// Created by Вадим Патрушев on 30.11.2026.
//

#ifndef OOD_ACCOUNTDATA_H
#define OOD_ACCOUNTDATA_H
#include <string>

struct AccountData
{
	int m_userId;
	std::optional<std::string> m_confirmedEmail;
};

#endif //OOD_ACCOUNTDATA_H
