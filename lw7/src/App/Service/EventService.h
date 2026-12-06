//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_EVENTSERVICE_H
#define OOD_EVENTSERVICE_H

#include "../../Domain/Entity/Event.h"
#include "../../Domain/Repository/EventRepositoryInterface.h"
#include "../../Domain/Repository/SessionReadRepositoryInterface.h"
#include "../Data/EventData.h"
#include "App/Input/CreateEventInput.h"
#include "ParticipationService.h"

#include <string>

class EventService
{
public:
	EventService(const SessionReadRepositoryInterface& session, EventRepositoryInterface& eventRepository, const ParticipationService& participationService);
	void Create(const CreateEventInput& input) const;
	std::vector<EventData> GetVisibleEvents() const;
	std::vector<std::string> GetWishes(int id) const;
	void Rename(int id, std::string name) const;
	void SetWishes(int id, std::vector<std::string> wishes) const;

private:
	bool CanView(const Event& event, int actorId) const;

	const SessionReadRepositoryInterface& m_session;
	EventRepositoryInterface& m_eventRepository;
	const ParticipationService& m_participationService;
};

#endif // OOD_EVENTSERVICE_H
