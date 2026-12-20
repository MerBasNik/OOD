//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Participation/Infrastructure/Repository/ParticipationRepository.h"

std::optional<Participation> ParticipationRepository::Find(const int id) const
{
	const auto found = m_participation.find(id);
	if (found == m_participation.end())
	{
		return std::nullopt;
	}
	return found->second;
}

void ParticipationRepository::Save(const Participation& participation)
{

	const int id = participation.GetBirthdayId();
	auto found = m_participation.find(id);
	if (found == m_participation.end())
	{
		m_participation.insert({ id, participation });
	}
	else
	{
		found->second = participation;
	}
}

std::vector<int> ParticipationRepository::GetGuestBirthdayIds(const UserId userId) const
{
	std::vector<int> ids;
	for (const auto& [id, participation] : m_participation)
	{
		if (participation.HasGuestAccess(userId))
		{
			ids.push_back(id);
		}
	}
	return ids;
}
