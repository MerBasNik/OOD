//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_INOTIFICATIONREPOSITORY_H
#define OOD_INOTIFICATIONREPOSITORY_H

#include "Notifications/Domain/Types/RecipientId.h"
#include <string>
#include <vector>

// TODO интерфейс можно убрать, вместо него буква I
class INotificationRepository
{
public:
	virtual ~INotificationRepository() = default;

	// TODO обращение к чужому домену
	// TODO уведомления это сущность
	// TODO методы репозитория должны быть на уровне сервиса
	// TODO заменить userId на другое название id
	virtual void Notify(RecipientId user, std::string message) = 0;
	virtual std::vector<std::string> Inbox(RecipientId user) const = 0;
};

#endif //OOD_INOTIFICATIONREPOSITORY_H