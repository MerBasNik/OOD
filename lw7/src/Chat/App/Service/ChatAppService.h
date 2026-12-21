//
// Created by Вадим Патрушев on 21.12.2026.
//

#ifndef OOD_CHATAPPSERVICE_H
#define OOD_CHATAPPSERVICE_H

#include "Chat/Domain/Service/ChatDomainService.h"
#include "Participation/App/Service/ParticipationService.h"

class ChatAppService
{
public:
	ChatAppService(const ParticipationService& participation, const ChatDomainService& chat);
	void Post(int birthdayId, std::string text) const;
	std::vector<Message> GetMessages(int birthdayId) const;

private:
	const ParticipationService& m_participation;
	const ChatDomainService& m_chat;
};

#endif // OOD_CHATAPPSERVICE_H
