//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_PARTICIPATION_H
#define OOD_PARTICIPATION_H

#include "User/Domain/Entity/User.h"
#include <map>
#include <optional>
#include <string>

class Participation
{
public:
	Participation(int birthdayId, UserId birthdayBoyId);
	Participation(int birthdayId, UserId birthdayBoyId, UserId organizer);
	const std::map<std::string, std::optional<UserId>>& GetInvitations(UserId userId) const;
	UserId GetOrganizerId() const;
	int GetBirthdayId() const;
	void Invite(const User& sender, std::string email);
	bool Accept(const User& user);
	bool HasGuestAccess(UserId userId) const;
	void RequireChatAccess(UserId userId) const;

private:
	int m_birthdayId;
	UserId m_organizerId;
	UserId m_birthdayBoyId;
	// TODO почему map
	std::map<std::string, std::optional<UserId>> m_invitations;

	void RequireManager(UserId userId) const;
};

#endif // OOD_PARTICIPATION_H
