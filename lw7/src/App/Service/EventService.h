//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_EVENTSERVICE_H
#define OOD_EVENTSERVICE_H

#include "../../Infrastructure/Repository/EventRepository.h"
#include "../../Infrastructure/Repository/Session.h"
#include "../Types/EventData.h"
#include "App/Input/CreateEventInput.h"

#include <string>

class ParticipationService;

class EventService
{
public:
	EventService(const Session& session, EventReadRepositoryInterface& eventRepository, const ParticipationService& participationService);
	void Create(CreateEventInput input) const;
	std::vector<EventData> GetVisibleEvents() const;
	std::vector<std::string> GetWishes(int id) const;
	void Rename(int id, std::string name) const;
	void SetWishes(int id, std::vector<std::string> wishes) const;

private:
	bool CanView(const Event& event, int actorId) const;

	const Session& m_session;
	EventReadRepositoryInterface& m_eventRepository;
	const ParticipationService& m_participationService;
};

#endif // OOD_EVENTSERVICE_H
