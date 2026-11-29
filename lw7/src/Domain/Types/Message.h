//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_MESSAGE_H
#define OOD_MESSAGE_H

#include <string>

struct Message
{
	int m_id;
	int m_author;
	std::string m_text;

	bool operator==(const Message&) const = default;
};

#endif // OOD_MESSAGE_H
