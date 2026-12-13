//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_EVENTREPOSITORYINTERFACE_H
#define OOD_EVENTREPOSITORYINTERFACE_H

#include "EventReadRepositoryInterface.h"

class EventRepositoryInterface : public EventReadRepositoryInterface
{
public:
	virtual bool Add(const BirthdayParty& event) = 0;
	virtual void Save(const BirthdayParty& event) = 0;
};

#endif // OOD_EVENTREPOSITORYINTERFACE_H
