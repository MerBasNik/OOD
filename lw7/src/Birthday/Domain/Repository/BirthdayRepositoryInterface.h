//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_IBIRTHDAYREPOSITORY_H
#define OOD_IBIRTHDAYREPOSITORY_H

#include "Birthday/Domain/Entity/Birthday.h"

class IBirthdayRepository
{
public:
	virtual ~IBirthdayRepository();
	virtual bool Add(const Birthday& birthday) = 0;
	virtual void Save(const Birthday& birthday) = 0;
	virtual std::optional<Birthday> GetById(int birthdayId) const = 0;
	virtual std::vector<Birthday> GetAll() const = 0;
};

#endif // OOD_IBIRTHDAYREPOSITORY_H
