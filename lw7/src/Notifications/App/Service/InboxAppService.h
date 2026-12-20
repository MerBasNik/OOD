//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_INBOXAPPSERVICE_H
#define OOD_INBOXAPPSERVICE_H

#include "Authorize/App/Service/AuthorizeAppService.h"
#include "Notifications/Domain/Service/InboxDomainService.h"
#include <vector>

class InboxAppService
{
public:
	InboxAppService(const InboxDomainService& inboxDomainService, const AuthorizeAppService& authorizeAppService);
	void Notify(UserId user, const std::string &message)const;
	std::vector<std::string> Inbox() const;

private:
	const InboxDomainService& m_inboxDomainService;
	const AuthorizeAppService& m_authorizeAppService;
};

#endif //OOD_INBOXAPPSERVICE_H
