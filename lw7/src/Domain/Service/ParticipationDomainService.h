//
// Created by Вадим Патрушев on 12.12.2026.
//

#ifndef OOD_PARTICIPATIONDOMAINSERVICE_H
#define OOD_PARTICIPATIONDOMAINSERVICE_H

#include "Domain/Repository/ParticipationRepositoryInterface.h"
#include "Domain/Entity/Birthday.h"

class ParticipationDomainService
{
public:
	ParticipationDomainService(ParticipationRepositoryInterface& participations);

	Participation Load(const Birthday& birthday) const;
	bool HasAccess(int id, UserId user) const;
	void Save(const Participation& participation) const;
	std::vector<int> GuestBirthdayIds(UserId user) const;

private:
	ParticipationRepositoryInterface& m_participations;
};

#endif // OOD_PARTICIPATIONDOMAINSERVICE_H
