//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_PARTICIPATION_H
#define OOD_PARTICIPATION_H

#include "Participation/Domain/Types/Message.h"
#include "User/Domain/Types/User.h"
#include <map>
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
	void Invite(UserId userId, std::string email);
	bool Accept(const User& user, const std::string& email);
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
	void VerifyUserAccept(UserId userId) const;
	void VerifyConfirmedEmail(const User& user, const std::string& email);
	void VerifyUserAccess(UserId userId) const;
};

#endif // OOD_PARTICIPATION_H
