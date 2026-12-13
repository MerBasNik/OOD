//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_ACCOUNT_H
#define OOD_ACCOUNT_H

#include "Domain/Types/UserId.h"
#include <optional>
#include <string>

struct Account
{
	UserId m_userId;
	std::optional<std::string> m_confirmedEmail;
};

#endif // OOD_ACCOUNT_H
