//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_EVENTSUMMARY_H
#define OOD_EVENTSUMMARY_H

#include <string>

struct EventSummary
{
	int m_id;
	std::string m_name;
	bool operator==(const EventSummary&) const = default;
};

#endif // OOD_EVENTSUMMARY_H
