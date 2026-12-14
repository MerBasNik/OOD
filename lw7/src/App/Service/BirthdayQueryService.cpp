//
// Created by Вадим Патрушев on 12.12.2026.
//

#include "BirthdayQueryService.h"
#include "ParticipationService.h"
#include <algorithm>
#include <stdexcept>

BirthdayQueryService::BirthdayQueryService(const UserService& userService, const BirthdayDomainService& birthdayService, const ParticipationDomainService& participationService)
	: m_userService(userService)
	, m_birthdayService(birthdayService)
	, m_participationService(participationService)
{
}

std::vector<BirthdayData> BirthdayQueryService::GetVisibleBirthdays() const
{
	const auto user = m_userService.Current();
	std::vector<BirthdayData> result;
	const auto guestBirthdayIds = m_participationService.GuestBirthdayIds(user.m_userId);
	for (const auto& birthday : m_birthdayService.GetAll())
	{
		if (birthday.CanManage(user.m_userId) || std::ranges::find(guestBirthdayIds, birthday.GetId()) != guestBirthdayIds.end())
		{
			result.push_back({ birthday.GetId(), birthday.GetName(), birthday.GetDate() });
		}
	}
	return result;
}

std::vector<std::string> BirthdayQueryService::GetWishes(const int id) const
{
	const auto user = m_userService.Current();
	const auto birthday = m_birthdayService.Require(id);
	if (!birthday.CanManage(user.m_userId) && !m_participationService.HasAccess(id, user.m_userId))
	{
		throw std::runtime_error("Список пожеланий доступен имениннику и гостям, которые приняли приглашение");
	}
	return birthday.GetWishes();
}
