//
// Created by Вадим Патрушев on 12.12.2026.
//

#ifndef OOD_BIRTHDAY_H
#define OOD_BIRTHDAY_H

#include "Domain/Types/UserId.h"
#include <string>
#include <vector>

class Birthday
{
public:
	Birthday(int birthdayId, UserId ownerId, std::string name);
	Birthday(int birthdayId, UserId organizer, UserId ownerId, std::string name);
	UserId GetOrganizerId() const;
	bool CanManage(UserId user) const;
	void SetDate(UserId user, const std::string& date);
	const std::string& GetDate() const;
	int GetId() const;
	UserId GetOwnerId() const;
	bool IsOwner(UserId actorId) const;
	void RequireOwner(UserId actorId) const;
	std::string GetName() const;
	std::vector<std::string> GetWishes() const;
	void Rename(UserId actorId, std::string name);
	void SetWishes(UserId actorId, std::vector<std::string> wishes);

private:
	int m_birthdayId;
	std::string m_date;
	UserId m_organizer;
	UserId m_ownerId;
	std::string m_name;
	std::vector<std::string> m_wishes;
};

#endif // OOD_BIRTHDAY_H
