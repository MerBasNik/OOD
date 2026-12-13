//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_EVENTREPOSITORY_H
#define OOD_EVENTREPOSITORY_H

#include "../../Domain/Entity/BirthdayParty.h"
#include "Domain/Repository/EventRepositoryInterface.h"

#include <map>

class EventRepository : public EventRepositoryInterface
{
public:
	std::optional<BirthdayParty> GetById(int eventId) const override;
	[[nodiscard]] bool Add(const BirthdayParty& event) override;
	void Save(const BirthdayParty& event) override;
	std::vector<BirthdayParty> GetAll() const override;

private:
	std::map<int, BirthdayParty> m_events;
};

#endif // OOD_EVENTREPOSITORY_H
