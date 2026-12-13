//
// Created by Вадим Патрушев on 12.12.2026.
//

#include "EventQueryService.h"
#include "ParticipationService.h"
#include <stdexcept>
#include <algorithm>

EventQueryService::EventQueryService(const AccountDomainService& account, const BirthdayDomainService& birthday, const ParticipationDomainService& participation)
	: m_account(account)
	, m_birthday(birthday)
	, m_participation(participation)
{
}

std::vector<EventData> EventQueryService::GetVisibleEvents() const
{
	const auto actor = m_account.Current();
	std::vector<EventData> result;
	const auto guestEventIds = m_participation.GuestEventIds(actor.m_userId);
	for (const auto& event : m_birthday.All())
	{
		if (event.CanManage(actor.m_userId) || std::ranges::find(guestEventIds, event.GetId()) != guestEventIds.end())
		{
			result.push_back({ event.GetId(), event.GetName(), event.GetDate() });
		}
	}
	return result;
}

std::vector<std::string> EventQueryService::GetWishes(const int id) const
{
	const auto actor = m_account.Current();
	const auto event = m_birthday.Require(id);
	if (!event.CanManage(actor.m_userId) && !m_participation.HasAccess(id, actor.m_userId))
	{
		throw std::runtime_error("Список пожеланий доступен имениннику и гостям, принявшим приглашение на этот праздник");
	}
	return event.GetWishes();
}
