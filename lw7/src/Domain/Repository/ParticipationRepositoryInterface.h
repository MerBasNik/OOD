//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_PARTICIPATIONREPOSITORYINTERFACE_H
#define OOD_PARTICIPATIONREPOSITORYINTERFACE_H

#include "ParticipationReadRepositoryInterface.h"
#include "../../Domain/Entity/Participation.h"

class ParticipationRepositoryInterface : public ParticipationReadRepositoryInterface
{
public:
	virtual void Save(const Participation& participation) = 0;
};

#endif // OOD_PARTICIPATIONREPOSITORYINTERFACE_H
