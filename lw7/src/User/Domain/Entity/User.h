//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_USER_H
#define OOD_USER_H

#include "User/Domain/Types/UserId.h"
#include <string>

struct User
{
	UserId m_userId;
	std::string m_email;
	std::string m_name;
};

#endif // OOD_USER_H
