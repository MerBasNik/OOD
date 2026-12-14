//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_PARTICIPATION_H
#define OOD_PARTICIPATION_H

#include "../Types/User.h"
#include "../Types/Message.h"
#include <map>
#include <string>
#include <vector>

class Participation
{
public:
	Participation(int birthdayId, UserId ownerId);
	Participation(int birthdayId, UserId ownerId, UserId organizer);
	const std::map<std::string, std::optional<UserId>>& GetInvitations(UserId userId) const;
	UserId GetOrganizer() const;
	int GetBirthdayId() const;
	void Invite(UserId userId, std::string email);
	bool Accept(const User& user, const std::string& email);
	bool HasGuestAccess(UserId userId) const;
	void Create(UserId userId, std::string text);
	const std::vector<Message>& GetParticipationMessages(UserId userId) const;

private:
	int m_birthdayId;
	UserId m_organizer;
	UserId m_ownerId;
	std::map<std::string, std::optional<int>> m_invitations;
	std::vector<Message> m_messages;

	void RequireParticipationAccess(UserId userId) const;
	void VerifyBirthdayOwner(UserId userId) const;
	void VerifyUserAccept(UserId userId) const;
	void VerifyConfirmedEmail(const User& user, const std::string& email);
	void VerifyUserAccess(UserId userId) const;
};

#endif // OOD_PARTICIPATION_H
