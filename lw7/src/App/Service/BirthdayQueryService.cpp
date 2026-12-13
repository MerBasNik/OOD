//
// Created by Вадим Патрушев on 12.12.2026.
//

#include "BirthdayQueryService.h"
#include "ParticipationService.h"
#include <stdexcept>
#include <algorithm>

BirthdayQueryService::BirthdayQueryService(const AccountDomainService& account, const BirthdayDomainService& birthday, const ParticipationDomainService& participation)
	: m_account(account)
	, m_birthday(birthday)
	, m_participation(participation)
{
}

std::vector<BirthdayData> BirthdayQueryService::GetVisibleBirthdays() const
{
	const auto actor = m_account.Current();
	std::vector<BirthdayData> result;
	const auto guestBirthdayIds = m_participation.GuestBirthdayIds(actor.m_userId);
	for (const auto& birthday : m_birthday.All())
	{
		if (birthday.CanManage(actor.m_userId) || std::ranges::find(guestBirthdayIds, birthday.GetId()) != guestBirthdayIds.end())
		{
			result.push_back({ birthday.GetId(), birthday.GetName(), birthday.GetDate() });
		}
	}
	return result;
}

std::vector<std::string> BirthdayQueryService::GetWishes(const int id) const
{
	const auto actor = m_account.Current();
	const auto birthday = m_birthday.Require(id);
	if (!birthday.CanManage(actor.m_userId) && !m_participation.HasAccess(id, actor.m_userId))
	{
		throw std::runtime_error("Список пожеланий доступен имениннику и гостям, принявшим приглашение на этот праздник");
	}
	return birthday.GetWishes();
}
