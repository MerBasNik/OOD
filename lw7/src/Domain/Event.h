//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_EVENT_H
#define OOD_EVENT_H

#include "EventInfo.h"
#include <string>
#include <vector>

class Event
{
public:
	Event(EventInfo info, std::string name);
	EventInfo GetInfo() const;
	std::string GetName() const;
	std::vector<std::string> GetWishes() const;
	void Rename(int actor, std::string name);
	void SetWishes(int actor, std::vector<std::string> wishes);

private:
	EventInfo m_info;
	std::string m_name;
	std::vector<std::string> m_wishes;
};

#endif // OOD_EVENT_H
