//
// Created by Вадим Патрушев on 21.12.2026.
//

#ifndef OOD_CHAT_H
#define OOD_CHAT_H

#include "Message.h"
#include "User/Domain/Entity/User.h"
#include <vector>

class Chat
{
public:
	explicit Chat(int birthdayId);
	int GetBirthdayId() const;
	void Post(const User& author, std::string text);
	// TODO отдельный репозиторий для сообщений
	const std::vector<Message>& GetMessages() const;

private:
	int m_birthdayId;
	std::vector<Message> m_messages;
};

#endif // OOD_CHAT_H
