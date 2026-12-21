//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_BIRTHDAYCONTROLLER_H
#define OOD_BIRTHDAYCONTROLLER_H

#include "Birthday/App/Service/BirthdayService.h"
#include "Birthday/App/Service/BirthdayQueryService.h"
#include <iosfwd>

class BirthdayController
{
public:
	BirthdayController(const BirthdayService& service, const BirthdayQueryService& queryService);
	void Create(std::istream& args) const;
	void SetDate(std::istream& args) const;
	void ListBirthdays() const;
	void AddWish(std::istream& args) const;
	void RemoveWish(std::istream& args) const;
	void ShowWishes(std::istream& args) const;

private:
	const BirthdayService& m_service;
	const BirthdayQueryService& m_queryService;
};

#endif // OOD_BIRTHDAYCONTROLLER_H
