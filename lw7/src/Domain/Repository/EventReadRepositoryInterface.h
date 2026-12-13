//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_EVENTREADREPOSITORYINTERFACE_H
#define OOD_EVENTREADREPOSITORYINTERFACE_H

#include "../../Domain/Entity/BirthdayParty.h"
#include <vector>
#include <optional>

class EventReadRepositoryInterface
{
public:
	virtual ~EventReadRepositoryInterface() = default;
	virtual std::optional<BirthdayParty> GetById(int eventId) const = 0;
	virtual std::vector<BirthdayParty> GetAll() const = 0;
};

#endif // OOD_EVENTREADREPOSITORYINTERFACE_H
