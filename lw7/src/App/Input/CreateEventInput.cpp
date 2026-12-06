//
// Created by Вадим Патрушев on 07.12.2026.
//

//
// Created by Вадим Патрушев on 30.11.2026.
//

#include "CreateEventInput.h"

CreateEventInput::CreateEventInput(int eventId, std::string name, std::vector<std::string> wishes)
	: m_eventId(eventId)
	, m_name(std::move(name))
	, m_wishes(std::move(wishes))
{
}

int CreateEventInput::GetEventId() const
{
	return m_eventId;
}

const std::string& CreateEventInput::GetEventName() const
{
	return m_name;
}

const std::vector<std::string>& CreateEventInput::GetWishes() const
{
	return m_wishes;
}
