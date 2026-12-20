//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_PARTICIPATIONREPOSITORYINTERFACE_H
#define OOD_PARTICIPATIONREPOSITORYINTERFACE_H

#include "Participation/Domain/Entity/Participation.h"
#include "Participation/Domain/Repository/ParticipationReadRepositoryInterface.h"

class ParticipationRepositoryInterface : public ParticipationReadRepositoryInterface
{
public:
	virtual void Save(const Participation& participation) = 0;
};

#endif // OOD_PARTICIPATIONREPOSITORYINTERFACE_H
