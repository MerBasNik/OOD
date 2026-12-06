//
// Created by Вадим Патрушев on 30.11.2026.
//

#ifndef OOD_CREATEEVENTINPUT_H
#define OOD_CREATEEVENTINPUT_H

#include <string>
#include <vector>

class CreateEventInput
{
public:
	CreateEventInput(int eventId, std::string name, std::vector<std::string> wishes);
	int GetEventId() const;
	const std::string& GetEventName() const;
	const std::vector<std::string>& GetWishes() const;

private:
	int m_eventId = 0;
	std::string m_name;
	std::vector<std::string> m_wishes;
};

#endif // OOD_CREATEEVENTINPUT_H
