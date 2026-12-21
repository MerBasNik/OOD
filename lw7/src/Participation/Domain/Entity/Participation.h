//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_PARTICIPATION_H
#define OOD_PARTICIPATION_H

#include "Participation/Domain/Types/Message.h"
#include "../../../User/Domain/Entity/User.h"
#include <map>
#include <optional>
#include <string>
#include <vector>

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
	void Create(const User& author, std::string text);
	const std::vector<Message>& GetParticipationMessages(UserId userId) const;

private:
	int m_birthdayId;
	UserId m_organizerId;
	UserId m_birthdayBoyId;
	std::map<std::string, std::optional<UserId>> m_invitations;
	std::vector<Message> m_messages;

	void RequireParticipationAccess(UserId userId) const;
	void RequireManager(UserId userId) const;
};

#endif // OOD_PARTICIPATION_H
