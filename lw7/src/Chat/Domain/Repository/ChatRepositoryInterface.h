//
// Created by Вадим Патрушев on 21.12.2026.
//

#ifndef OOD_CHATREPOSITORYINTERFACE_H
#define OOD_CHATREPOSITORYINTERFACE_H

#include "Chat/Domain/Entity/Chat.h"

class ChatRepositoryInterface
{
public:
	virtual ~ChatRepositoryInterface() = default;
	virtual Chat* GetChat(int birthdayId) = 0;
	virtual void Save(Chat chat) = 0;
};

#endif // OOD_CHATREPOSITORYINTERFACE_H
