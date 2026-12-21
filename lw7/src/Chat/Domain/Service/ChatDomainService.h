//
// Created by Вадим Патрушев on 21.12.2026.
//

#ifndef OOD_CHATDOMAINSERVICE_H
#define OOD_CHATDOMAINSERVICE_H

#include "Chat/Domain/Repository/ChatRepositoryInterface.h"

class ChatDomainService
{
public:
	explicit ChatDomainService(ChatRepositoryInterface& repository);
	void Post(int birthdayId, const User& author, std::string text) const;
	std::vector<Message> GetMessages(int birthdayId) const;

private:
	ChatRepositoryInterface& m_repository;
};

#endif // OOD_CHATDOMAINSERVICE_H
