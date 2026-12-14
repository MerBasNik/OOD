//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_PARTICIPATIONSERVICE_H
#define OOD_PARTICIPATIONSERVICE_H

#include "Domain/Service/UserService.h"
#include "Domain/Service/BirthdayDomainService.h"
#include "Domain/Service/ParticipationDomainService.h"

class ParticipationService
{
public:
	ParticipationService(const UserService& userService, const BirthdayDomainService& birthdayService, const ParticipationDomainService& participationService);
	std::vector<int> GetGuestBirthdayIds(UserId userId) const;
	std::map<std::string, std::optional<UserId>> GetInvitations(int id) const;
	void Invite(int id, std::string email) const;
	void Accept(int id, const std::string& email) const;
	void Create(int id, std::string text) const;
	std::vector<Message> GetParticipationMessages(int id) const;
	bool HasAccess(int id, UserId userId) const;

private:
	const UserService& m_userService;
	const BirthdayDomainService& m_birthdayService;
	const ParticipationDomainService& m_participationService;
};

#endif
