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
	Participation(int eventId, int ownerId);
	int GetEventId() const;
	void Invite(int actorId, std::string email);
	void Accept(const Account& actor, const std::string& email);
	bool HasGuestAccess(int actorId) const;
	void Create(int actorId, std::string text);
	const std::vector<Message>& GetParticipationMessages(int actorId) const;

private:
	int m_eventId;
	int m_ownerId;
	std::map<std::string, std::optional<int>> m_invitations;
	std::vector<Message> m_messages;

	void RequireParticipationAccess(int actorId) const;
	void VerifyEventOwner(int actorId) const;
	void VerifyAccountAccept(int actorId) const;
	void VerifyConfirmedEmail(const Account& actor, const std::string& email);
	void VerifyAccountAccess(int actorId) const;
};

#endif // OOD_PARTICIPATION_H
