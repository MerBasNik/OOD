//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_INBOXREPOSITORY_H
#define OOD_INBOXREPOSITORY_H

#include "Notifications/Domain/Repository/INotificationRepository.h"
#include <map>

class NotificationRepository : public INotificationRepository
{
public:
	void Notify(RecipientId user, std::string message) override;
	std::vector<std::string> Inbox(RecipientId user) const override;

private:
	std::map<RecipientId, std::vector<std::string>> m_inbox;
};

#endif // OOD_INBOXREPOSITORY_H
