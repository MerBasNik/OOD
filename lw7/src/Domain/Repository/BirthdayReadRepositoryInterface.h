//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_BIRTHDAYREADREPOSITORYINTERFACE_H
#define OOD_BIRTHDAYREADREPOSITORYINTERFACE_H

#include "../../Domain/Entity/Birthday.h"
#include <vector>
#include <optional>

class BirthdayReadRepositoryInterface
{
public:
	virtual ~BirthdayReadRepositoryInterface() = default;
	virtual std::optional<Birthday> GetById(int birthdayId) const = 0;
	virtual std::vector<Birthday> GetAll() const = 0;
};

#endif // OOD_BIRTHDAYREADREPOSITORYINTERFACE_H
