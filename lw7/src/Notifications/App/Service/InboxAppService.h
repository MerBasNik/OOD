//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_INBOXAPPSERVICE_H
#define OOD_INBOXAPPSERVICE_H

#include "User/Domain/Types/UserId.h"
#include "Notifications/Domain/Service/InboxDomainService.h"
#include <vector>

class InboxAppService
{
public:
	explicit InboxAppService(const InboxDomainService& inboxDomainService);
	void Notify(UserId user, std::string message);
	std::vector<std::string> Inbox(UserId user) const;

private:
	const InboxDomainService& m_inboxDomainService;
};

#endif //OOD_INBOXAPPSERVICE_H
