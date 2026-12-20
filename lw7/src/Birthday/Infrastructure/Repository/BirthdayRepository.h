//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_BIRTHDAYREPOSITORY_H
#define OOD_BIRTHDAYREPOSITORY_H

#include "Birthday/Domain/Entity/Birthday.h"
#include "Birthday/Domain/Repository/BirthdayRepositoryInterface.h"

#include <map>

class BirthdayRepository : public BirthdayRepositoryInterface
{
public:
	std::optional<Birthday> GetById(int birthdayId) const override;
	[[nodiscard]] bool Add(const Birthday& birthday) override;
	void Save(const Birthday& birthday) override;
	std::vector<Birthday> GetAll() const override;

private:
	std::map<int, Birthday> m_birthdays;
};

#endif // OOD_BIRTHDAYREPOSITORY_H
