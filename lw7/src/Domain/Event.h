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
	Event(int id, int ownerId, std::string name);
	int GetId() const;
	int GetOwnerId() const;
	bool IsOwner(int actor) const;
	void RequireOwner(int actor) const;
	std::string GetName() const;
	std::vector<std::string> GetWishes() const;
	void Rename(int actor, std::string name);
	void SetWishes(int actor, std::vector<std::string> wishes);

private:
	int m_id;
	int m_ownerId;
	std::string m_name;
	std::vector<std::string> m_wishes;
};

#endif // OOD_EVENT_H
