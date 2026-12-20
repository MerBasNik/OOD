//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_BIRTHDAYREPOSITORYINTERFACE_H
#define OOD_BIRTHDAYREPOSITORYINTERFACE_H

#include "Birthday/Domain/Repository/BirthdayReadRepositoryInterface.h"

class BirthdayRepositoryInterface : public BirthdayReadRepositoryInterface
{
public:
	virtual bool Add(const Birthday& birthday) = 0;
	virtual void Save(const Birthday& birthday) = 0;
};

#endif // OOD_BIRTHDAYREPOSITORYINTERFACE_H
