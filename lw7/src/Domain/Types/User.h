//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_USER_H
#define OOD_USER_H

#include "Domain/Types/UserId.h"
#include <optional>
#include <string>

struct User
{
	UserId m_userId;
	std::optional<std::string> m_confirmedEmail;
};

#endif // OOD_USER_H
