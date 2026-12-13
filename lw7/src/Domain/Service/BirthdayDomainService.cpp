//
// Created by Вадим Патрушев on 14.12.2026.
//

#include "BirthdayDomainService.h"

BirthdayDomainService::BirthdayDomainService(EventRepositoryInterface& events)
		: m_events(events)
{
}

Birthday BirthdayDomainService::Require(const int id) const
{
	auto event = m_events.GetById(id);
	if (!event)
	{
		throw std::runtime_error("Праздник с таким номером не найден");
	}
	return *event;
}

void BirthdayDomainService::Add(const Birthday& event) const
{
	if (!m_events.Add(event))
	{
		throw std::runtime_error("Праздник с таким номером уже существует");
	}
}

void BirthdayDomainService::Save(const Birthday& event) const
{
	m_events.Save(event);
}

std::vector<Birthday> BirthdayDomainService::All() const
{
	return m_events.GetAll();
}
