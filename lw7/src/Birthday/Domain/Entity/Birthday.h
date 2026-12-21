//
// Created by Вадим Патрушев on 12.12.2026.
//

#ifndef OOD_BIRTHDAY_H
#define OOD_BIRTHDAY_H

#include "User/Domain/Types/UserId.h"
#include <string>
#include <vector>

inline int m_birthdayCount = 0;

class Birthday
{
public:
	Birthday(UserId birthdayBoyId, std::string name);
	Birthday(UserId organizer, UserId birthdayBoyId, std::string name);
	UserId GetOrganizerId() const;
	bool CanManage(UserId user) const;
	void SetDate(UserId user, const std::string& date);
	const std::string& GetDate() const;
	int GetId() const;
	UserId GetBirthdayBoyId() const;
	bool IsBirthdayBoy(UserId userId) const;
	void RequireBirthdayBoy(UserId userId) const;
	std::string GetName() const;
	std::vector<std::string> GetWishes() const;
	void Rename(UserId userId, std::string name);
	void SetWishes(UserId userId, std::vector<std::string> wishes);
	void AddWish(UserId userId, std::string wish);
	void RemoveWish(UserId userId, int number);

private:
	int m_birthdayId;
	std::string m_date;
	UserId m_organizerId;
	UserId m_birthdayBoyId;
	std::string m_name;
	std::vector<std::string> m_wishes;
};

#endif // OOD_BIRTHDAY_H
