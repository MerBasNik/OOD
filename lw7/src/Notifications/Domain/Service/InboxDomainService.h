//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_INBOXDOMAINSERVICE_H
#define OOD_INBOXDOMAINSERVICE_H

#include "Notifications/Domain/Repository/InboxRepositoryInterface.h"

class InboxDomainService
{
public:
	explicit InboxDomainService(InboxRepositoryInterface& inboxRepository);
	void Notify(UserId user, const std::string &message)const;
	std::vector<std::string> Inbox(UserId user) const;

private:
	InboxRepositoryInterface& m_inboxRepository;
};

#endif //OOD_INBOXDOMAINSERVICE_H
