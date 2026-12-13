//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_EVENTREPOSITORY_H
#define OOD_EVENTREPOSITORY_H

#include "../../Domain/Entity/Birthday.h"
#include "Domain/Repository/EventRepositoryInterface.h"

#include <map>

class EventRepository : public EventRepositoryInterface
{
public:
	std::optional<Birthday> GetById(int eventId) const override;
	[[nodiscard]] bool Add(const Birthday& event) override;
	void Save(const Birthday& event) override;
	std::vector<Birthday> GetAll() const override;

private:
	std::map<int, Birthday> m_events;
};

#endif // OOD_EVENTREPOSITORY_H
