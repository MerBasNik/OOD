//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_PARTICIPATIONREPOSITORY_H
#define OOD_PARTICIPATIONREPOSITORY_H

#include "Participation/Domain/Entity/Participation.h"
#include "Participation/Domain/Repository/ParticipationRepositoryInterface.h"

class ParticipationRepository : public ParticipationRepositoryInterface
{
public:
	std::vector<int> GetGuestBirthdayIds(UserId userId) const override;
	std::optional<Participation> Find(int id) const override;
	void Save(const Participation& participation) override;

private:
	std::map<int, Participation> m_participation;
};

#endif // OOD_PARTICIPATIONREPOSITORY_H
