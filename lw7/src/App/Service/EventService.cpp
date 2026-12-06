//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "./EventService.h"
#include "./ParticipationService.h"
#include "App/Input/CreateEventInput.h"
#include "Infrastructure/Repository/SessionRepository.h"

#include <stdexcept>
#include <utility>

EventService::EventService(const SessionRepositoryInterface& session, EventRepository& eventRepository, const ParticipationService& participationService)
	: m_session(session)
	, m_eventRepository(eventRepository)
	, m_participationService(participationService)
{
}

void EventService::Create(CreateEventInput input) const
{
	const auto account = input.GetAccountData();

	Event event(input.GetEventId(), account.m_userId, std::move(input.GetEventName()));
	event.SetWishes(account.m_userId, std::move(input.GetWishes()));
	m_eventRepository.Add(event);
}

std::vector<EventData> EventService::GetVisibleEvents() const
{
	const auto actor = m_session.Current();
	std::vector<EventData> result;
	for (const auto id : m_eventRepository.GetIds())
	{
		auto event = m_eventRepository.Load(id);
		if (CanView(event, actor.m_userId))
		{
			result.push_back({ id, event.GetName() });
		}
	}
	return result;
}

std::vector<std::string> EventService::GetWishes(const int id) const
{
	const auto actor = m_session.Current();
	const auto event = m_eventRepository.Load(id);
	if (!CanView(event, actor.m_userId))
	{
		throw std::runtime_error("Список пожеланий доступен имениннику и гостям, принявшим приглашение на этот праздник");
	}
	return event.GetWishes();
}

void EventService::Rename(const int id, std::string name) const
{
	auto actor = m_session.Current();
	auto event = m_eventRepository.Load(id);
	event.Rename(actor.m_userId, std::move(name));
	m_eventRepository.Save(event);
}

void EventService::SetWishes(const int id, std::vector<std::string> wishes) const
{
	const auto actor = m_session.Current();
	auto event = m_eventRepository.Load(id);
	event.SetWishes(actor.m_userId, std::move(wishes));
	m_eventRepository.Save(event);
}

bool EventService::CanView(const Event& event, const int actorId) const
{
	return event.IsOwner(actorId) || m_participationService.HasAccess(event.GetId(), actorId);
}