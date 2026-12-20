//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_INBOXREPOSITORY_H
#define OOD_INBOXREPOSITORY_H

#include "Notifications/Domain/Repository/InboxRepositoryInterface.h"
#include <map>

class InboxRepository : public InboxRepositoryInterface
{
public:
	void Notify(UserId user, std::string message) override;
	std::vector<std::string> Inbox(UserId user) const override;

private:
	std::map<UserId, std::vector<std::string>> m_inbox;
};

#endif // OOD_INBOXREPOSITORY_H
