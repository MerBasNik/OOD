//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_PARTICIPATIONCONTROLLER_H
#define OOD_PARTICIPATIONCONTROLLER_H

#include "Participation/App/Service/ParticipationService.h"
#include <iosfwd>

class ParticipationController
{
public:
	explicit ParticipationController(const ParticipationService& service);
	void ShowPeople(std::istream& args) const;
	void Invite(std::istream& args) const;
	void Accept(std::istream& args) const;
	void Post(std::istream& args) const;
	void ShowChat(std::istream& args) const;

private:
	const ParticipationService& m_service;
};

#endif // OOD_PARTICIPATIONCONTROLLER_H
