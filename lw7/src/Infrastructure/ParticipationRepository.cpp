//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "ParticipationRepository.h"

std::optional<Participation> ParticipationRepository::Find(const int id) const
{
	const auto found = m_groups.find(id);
	if (found == m_groups.end())
	{
		return std::nullopt;
	}
	return found->second;
}

void ParticipationRepository::Save(const Participation& group)
{

	const int id = group.GetId();
	auto found = m_groups.find(id);
	if (found == m_groups.end())
	{
		m_groups.insert({ id, group });
	}
	else
	{
		found->second = group;
	}
}
