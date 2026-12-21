//
// Created by Вадим Патрушев on 21.12.2026.
//

#ifndef OOD_CHATREPOSITORY_H
#define OOD_CHATREPOSITORY_H

#include "Chat/Domain/Repository/ChatRepositoryInterface.h"
#include <map>

class ChatRepository : public ChatRepositoryInterface
{
public:
	Chat* GetChat(int birthdayId) override;
	void Save(Chat chat) override;

private:
	std::map<int, Chat> m_chats;
};

#endif // OOD_CHATREPOSITORY_H
