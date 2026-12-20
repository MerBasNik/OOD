//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_MESSAGE_H
#define OOD_MESSAGE_H

#include "User/Domain/Types/UserId.h"
#include <string>

struct Message
{
	int m_birthdayId;
	UserId m_author;
	std::string m_authorName;
	std::string m_text;
};

#endif // OOD_MESSAGE_H
