//
// Created by Вадим Патрушев on 14.12.2026.
//

#include "Participation/Domain/Service/ParticipationDomainService.h"

ParticipationDomainService::ParticipationDomainService(ParticipationRepositoryInterface& participations)
	: m_participationsRepository(participations)
{
}

Participation ParticipationDomainService::Load(const Birthday& birthday) const
{
	auto participation = m_participationsRepository.Find(birthday.GetId());
	if (participation)
	{
		return *participation;
	}
	return Participation(birthday.GetId(), birthday.GetBirthdayBoyId(), birthday.GetOrganizerId());
}

bool ParticipationDomainService::HasAccess(const int id, const UserId user) const
{
	const auto participation = m_participationsRepository.Find(id);
	return participation && participation->HasGuestAccess(user);
}

void ParticipationDomainService::Save(const Participation& participation) const
{
	m_participationsRepository.Save(participation);
}

std::vector<int> ParticipationDomainService::GuestBirthdayIds(const UserId user) const
{
	return m_participationsRepository.GetGuestBirthdayIds(user);
}
