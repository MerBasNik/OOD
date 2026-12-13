//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_PARTICIPATION_H
#define OOD_PARTICIPATION_H

#include "../Types/Account.h"
#include "../Types/Message.h"
#include <map>
#include <string>
#include <vector>

class Participation
{
public:
	Participation(int birthdayId, UserId ownerId);
	Participation(int birthdayId, UserId ownerId, UserId organizer);
	const std::map<std::string, std::optional<UserId>>& GetInvitations(UserId actorId) const;
	UserId GetOrganizer() const;
	int GetBirthdayId() const;
	void Invite(UserId actorId, std::string email);
	bool Accept(const Account& actor, const std::string& email);
	bool HasGuestAccess(UserId actorId) const;
	void Create(UserId actorId, std::string text);
	const std::vector<Message>& GetParticipationMessages(UserId actorId) const;

private:
	int m_birthdayId;
	UserId m_organizer;
	UserId m_ownerId;
	std::map<std::string, std::optional<int>> m_invitations;
	std::vector<Message> m_messages;

	void RequireParticipationAccess(UserId actorId) const;
	void VerifyBirthdayOwner(UserId actorId) const;
	void VerifyAccountAccept(UserId actorId) const;
	void VerifyConfirmedEmail(const Account& actor, const std::string& email);
	void VerifyAccountAccess(UserId actorId) const;
};

#endif // OOD_PARTICIPATION_H
