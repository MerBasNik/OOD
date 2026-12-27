//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_IPARTICIPATIONREPOSITORY_H
#define OOD_IPARTICIPATIONREPOSITORY_H

#include "Participation/Domain/Entity/Participation.h"
#include "Participation/Domain/Repository/ParticipationReadRepositoryInterface.h"

// TODO зачем нужен отдельный интерфейс?
// TODO отдельная модель для чтения приглашенных людей

class IParticipationRepository
{
public:
	virtual ~IParticipationRepository() = default;
	virtual std::vector<int> GetGuestBirthdayIds(UserId userId) const = 0;
	virtual std::optional<Participation> Find(int id) const = 0;
	virtual void Save(const Participation& participation) = 0;
};

#endif // OOD_IPARTICIPATIONREPOSITORY_H
