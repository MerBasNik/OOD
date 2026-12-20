//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_PARTICIPATIONREADREPOSITORYINTERFACE_H
#define OOD_PARTICIPATIONREADREPOSITORYINTERFACE_H

#include "Participation/Domain/Entity/Participation.h"
#include <optional>
#include <vector>

class ParticipationReadRepositoryInterface
{
public:
	virtual ~ParticipationReadRepositoryInterface() = default;
	virtual std::vector<int> GetGuestBirthdayIds(UserId userId) const = 0;
	virtual std::optional<Participation> Find(int id) const = 0;
};

#endif // OOD_PARTICIPATIONREADREPOSITORYINTERFACE_H
