//
// Created by Вадим Патрушев on 21.12.2026.
//

#ifndef OOD_ICHATREPOSITORY_H
#define OOD_ICHATREPOSITORY_H

#include "Chat/Domain/Entity/Chat.h"

class IChatRepository
{
public:
	virtual ~IChatRepository() = default;
	virtual Chat* GetChat(int birthdayId) = 0;
	virtual void Save(Chat chat) = 0;
};

#endif // OOD_ICHATREPOSITORY_H
