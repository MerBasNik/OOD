//
// Created by Вадим Патрушев on 21.12.2026.
//

#ifndef OOD_CHATCONTROLLER_H
#define OOD_CHATCONTROLLER_H

#include "Chat/App/Service/ChatAppService.h"
#include <iosfwd>

class ChatController
{
public:
	explicit ChatController(const ChatAppService& service);
	void Post(std::istream& args) const;
	void ShowChat(std::istream& args) const;

private:
	const ChatAppService& m_service;
};

#endif // OOD_CHATCONTROLLER_H
