//
// Created by Вадим Патрушев on 07.12.2026.
//

#include "CreateBirthdayInput.h"

CreateBirthdayInput::CreateBirthdayInput(int birthdayId, std::string name, std::vector<std::string> wishes)
	: m_birthdayId(birthdayId)
	, m_name(std::move(name))
	, m_wishes(std::move(wishes))
{
}

int CreateBirthdayInput::GetBirthdayId() const
{
	return m_birthdayId;
}

const std::string& CreateBirthdayInput::GetBirthdayName() const
{
	return m_name;
}

const std::vector<std::string>& CreateBirthdayInput::GetWishes() const
{
	return m_wishes;
}
