//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_INBOXREPOSITORYINTERFACE_H
#define OOD_INBOXREPOSITORYINTERFACE_H

#include "User/Domain/Types/UserId.h"
#include <string>
#include <vector>

class InboxRepositoryInterface
{
public:
	virtual ~InboxRepositoryInterface() = default;
	virtual void Notify(UserId user, std::string message) = 0;
	virtual std::vector<std::string> Inbox(UserId user) const = 0;
};

#endif //OOD_INBOXREPOSITORYINTERFACE_H
