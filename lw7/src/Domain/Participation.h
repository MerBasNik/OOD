//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_PARTICIPATION_H
#define OOD_PARTICIPATION_H

#include "Types/Account.h"
#include "Types/Message.h"
#include <map>
#include <string>
#include <vector>

class Participation
{
public:
	Participation(int eventId, int ownerId);
	int GetId() const;
	void Invite(int actor, std::string address);
	void Accept(const Account& actor, const std::string& address);
	bool HasGuestAccess(int actor) const;
	void Create(int actor, std::string text);
	std::vector<Message> GetParticipationMessages(int actor) const;

private:
	int m_eventId;
	int m_ownerId;
	std::map<std::string, std::optional<int>> m_invitations;
	std::vector<Message> m_messages;

	void RequireParticipationAccess(int actor) const;
};

#endif // OOD_PARTICIPATION_H
