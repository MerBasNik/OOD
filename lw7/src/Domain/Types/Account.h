//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_ACCOUNT_H
#define OOD_ACCOUNT_H

#include <optional>
#include <string>

struct Account
{
	int m_userId;
	std::optional<std::string> m_confirmedEmail;
};

#endif // OOD_ACCOUNT_H
