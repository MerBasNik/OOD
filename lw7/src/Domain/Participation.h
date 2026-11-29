//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_PARTICIPATION_H
#define OOD_PARTICIPATION_H

#include "EventInfo.h"
#include "Types/Account.h"
#include "Types/Message.h"
#include <map>
#include <string>
#include <vector>

class Participation
{
public:
	explicit Participation(EventInfo event);
	int GetId() const;
	void Invite(int actor, std::string address);
	void Accept(const Account& actor, const std::string& address);
	bool HasGuestAccess(int actor) const;
	void Create(int actor, std::string text);
	std::vector<Message> GetParticipationMessages(int actor) const;

private:
	void RequireParticipationAccess(int actor) const;

	EventInfo m_event;
	std::map<std::string, std::optional<int>> m_invitations;
	std::vector<Message> m_messages;
};

#endif // OOD_PARTICIPATION_H
