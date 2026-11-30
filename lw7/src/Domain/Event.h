//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_EVENT_H
#define OOD_EVENT_H

#include <string>
#include <vector>

class Event
{
public:
	Event(int eventId, int ownerId, std::string name);
	int GetId() const;
	int GetOwnerId() const;
	bool IsOwner(int actorId) const;
	void RequireOwner(int actorId) const;
	std::string GetName() const;
	std::vector<std::string> GetWishes() const;
	void Rename(int actorId, std::string name);
	void SetWishes(int actorId, std::vector<std::string> wishes);

private:
	int m_eventId;
	int m_ownerId;
	std::string m_name;
	std::vector<std::string> m_wishes;
};

#endif // OOD_EVENT_H
