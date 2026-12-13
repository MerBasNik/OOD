//
// Created by Вадим Патрушев on 14.12.2026.
//

#include "ParticipationDomainService.h"

ParticipationDomainService::ParticipationDomainService(ParticipationRepositoryInterface& participations)
		: m_participations(participations)
{
}

Participation ParticipationDomainService::Load(const Birthday& event) const
{
	auto existing = m_participations.Find(event.GetId());
	if (existing)
	{
		return *existing;
	}
	return Participation(event.GetId(), event.GetOwnerId(), event.GetOrganizerId());
}

bool ParticipationDomainService::HasAccess(int id, UserId user) const
{
	auto participation = m_participations.Find(id);
	return participation && participation->HasGuestAccess(user);
}

void ParticipationDomainService::Save(const Participation& participation) const
{
	m_participations.Save(participation);
}

std::vector<int> ParticipationDomainService::GuestEventIds(UserId user) const
{
	return m_participations.GetGuestEventIds(user);
}
