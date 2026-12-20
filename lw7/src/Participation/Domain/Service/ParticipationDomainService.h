//
// Created by Вадим Патрушев on 12.12.2026.
//

#ifndef OOD_PARTICIPATIONDOMAINSERVICE_H
#define OOD_PARTICIPATIONDOMAINSERVICE_H

#include "Birthday/Domain/Entity/Birthday.h"
#include "Participation/Domain/Repository/ParticipationRepositoryInterface.h"

class ParticipationDomainService
{
public:
	ParticipationDomainService(ParticipationRepositoryInterface& participations);

	Participation Load(const Birthday& birthday) const;
	bool HasAccess(int id, UserId user) const;
	void Save(const Participation& participation) const;
	std::vector<int> GuestBirthdayIds(UserId user) const;

private:
	ParticipationRepositoryInterface& m_participationsRepository;
};

#endif // OOD_PARTICIPATIONDOMAINSERVICE_H
