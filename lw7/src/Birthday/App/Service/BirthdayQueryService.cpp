//
// Created by Вадим Патрушев on 12.12.2026.
//

#include "Birthday/App/Service/BirthdayQueryService.h"
#include "Participation/App/Service/ParticipationService.h"
#include <algorithm>
#include <stdexcept>

BirthdayQueryService::BirthdayQueryService(const ParticipationRepositoryInterface& participationRepository, const BirthdayRepositoryInterface& birthdayRepository, const AuthorizeReadRepositoryInterface& authorizeRepository)
	: m_participationsRepository(participationRepository)
	, m_birthdaysRepository(birthdayRepository)
	, m_authorizeRepository(authorizeRepository)
{
}

std::vector<BirthdayData> BirthdayQueryService::GetVisibleBirthdays() const
{
	const auto user = GetCurrent();
	std::vector<BirthdayData> result;
	const auto guestBirthdayIds = m_participationsRepository.GetGuestBirthdayIds(user.m_userId);
	for (const auto& birthday : m_birthdaysRepository.GetAll())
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
	const auto user = GetCurrent();
	const auto birthday = Require(id);
	if (!birthday.CanManage(user.m_userId) && !HasAccess(id, user.m_userId))
	{
		throw std::runtime_error("Список пожеланий доступен имениннику и гостям, которые приняли приглашение");
	}
	return birthday.GetWishes();
}

User BirthdayQueryService::GetCurrent() const
{
	auto user = m_authorizeRepository.GetCurrent();
	if (!user)
	{
		throw std::runtime_error("Сначала войдите в аккаунт");
	}
	return *user;
}

Birthday BirthdayQueryService::Require(const int id) const
{
	auto birthday = m_birthdaysRepository.GetById(id);
	if (!birthday)
	{
		throw std::runtime_error("Праздник с таким номером не найден");
	}
	return *birthday;
}

bool BirthdayQueryService::HasAccess(const int id, const UserId user) const
{
	const auto participation = m_participationsRepository.Find(id);
	return participation && participation->HasGuestAccess(user);
}
