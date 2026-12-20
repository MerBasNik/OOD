//
// Created by Вадим Патрушев on 30.11.2026.
//

#ifndef OOD_CREATEBIRTHDAYINPUT_H
#define OOD_CREATEBIRTHDAYINPUT_H

#include <string>
#include <vector>

class CreateBirthdayInput
{
public:
	CreateBirthdayInput(std::string name, std::vector<std::string> wishes);
	const std::string& GetBirthdayName() const;
	const std::vector<std::string>& GetWishes() const;

private:
	std::string m_name;
	std::vector<std::string> m_wishes;
};

#endif // OOD_CREATEBIRTHDAYINPUT_H
