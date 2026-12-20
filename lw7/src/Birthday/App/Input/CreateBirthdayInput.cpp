//
// Created by Вадим Патрушев on 07.12.2026.
//

#include "Birthday/App/Input/CreateBirthdayInput.h"

CreateBirthdayInput::CreateBirthdayInput(std::string name, std::vector<std::string> wishes)
	: m_name(std::move(name))
	, m_wishes(std::move(wishes))
{
}

const std::string& CreateBirthdayInput::GetBirthdayName() const
{
	return m_name;
}

const std::vector<std::string>& CreateBirthdayInput::GetWishes() const
{
	return m_wishes;
}
