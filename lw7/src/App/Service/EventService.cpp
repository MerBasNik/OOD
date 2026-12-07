//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "EventService.h"
#include "ParticipationService.h"
#include <stdexcept>
#include <utility>

EventService::EventService(const SessionReadRepositoryInterface& session, EventRepositoryInterface& eventRepository, const ParticipationService& participationService)
	: m_session(session)
	, m_eventRepository(eventRepository)
	, m_participationService(participationService)
{
}

void EventService::Create(const CreateEventInput& input) const
{
	const auto account = m_session.GetCurrent();

	Event event(input.GetEventId(), account.m_userId, input.GetEventName());
	event.SetWishes(account.m_userId, input.GetWishes());
	m_eventRepository.Add(event);
}

std::vector<EventData> EventService::GetVisibleEvents() const
{
	const auto actor = m_session.GetCurrent();
	std::vector<EventData> result;
	const auto guestEventIds = m_participationService.GetGuestEventIds(actor.m_userId);
	for (const auto& event : m_eventRepository.GetAll())
	{
		if (event.IsOwner(actor.m_userId) || std::ranges::find(guestEventIds, event.GetId()) != guestEventIds.end())
		{
			result.push_back({ event.GetId(), event.GetName() });
		}
	}
	return result;
}

std::vector<std::string> EventService::GetWishes(const int id) const
{
	const auto actor = m_session.GetCurrent();
	const auto event = m_eventRepository.GetById(id);
	if (!CanView(event, actor.m_userId))
	{
		throw std::runtime_error("Список пожеланий доступен имениннику и гостям, принявшим приглашение на этот праздник");
	}
	return event.GetWishes();
}

void EventService::Rename(const int id, std::string name) const
{
	auto actor = m_session.GetCurrent();
	auto event = m_eventRepository.GetById(id);
	event.Rename(actor.m_userId, std::move(name));
	m_eventRepository.Save(event);
}

void EventService::SetWishes(const int id, std::vector<std::string> wishes) const
{
	const auto actor = m_session.GetCurrent();
	auto event = m_eventRepository.GetById(id);
	event.SetWishes(actor.m_userId, std::move(wishes));
	m_eventRepository.Save(event);
}

bool EventService::CanView(const Event& event, const int actorId) const
{
	return event.IsOwner(actorId) || m_participationService.HasAccess(event.GetId(), actorId);
}
