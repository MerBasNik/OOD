//
// Created by Вадим Патрушев on 30.11.2026.
//

#ifndef OOD_CREATEEVENTINPUT_H
#define OOD_CREATEEVENTINPUT_H
#include "App/Data/AccountData.h"
#include <string>
#include <vector>

class CreateEventInput
{
public:
	AccountData GetAccountData();
	int GetEventId();
	std::string GetEventName();
	std::vector<std::string> GetWishes();

private:
	AccountData m_account;
	int m_eventId = 0;
	std::string m_name;
	std::vector<std::string> wishes;
};

#endif //OOD_CREATEEVENTINPUT_H
