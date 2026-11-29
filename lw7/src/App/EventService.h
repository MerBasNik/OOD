//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_EVENTSERVICE_H
#define OOD_EVENTSERVICE_H

#include "../Infrastructure/EventRepository.h"
#include "../Infrastructure/Session.h"
#include "Types/EventSummary.h"
#include <string>
#include <utility>

class ParticipationService;

class EventService
{
public:
	EventService(const Session& session, EventRepository& eventRepository, const ParticipationService& participationService);
	void Create(int eventId, std::string name, std::vector<std::string> wishes) const;
	std::vector<EventSummary> GetVisibleEvents() const;
	std::vector<std::string> GetWishes(int id) const;
	void Rename(int id, std::string name) const;
	void SetWishes(int id, std::vector<std::string> wishes) const;

private:
	bool CanView(const Event& event, int actor) const;

	const Session& m_session;
	EventRepository& m_eventRepository;
	const ParticipationService& m_participationService;
};

#endif // OOD_EVENTSERVICE_H
