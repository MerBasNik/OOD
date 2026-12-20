//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_PARTICIPATIONSERVICE_H
#define OOD_PARTICIPATIONSERVICE_H

#include "Birthday/Domain/Service/BirthdayDomainService.h"
#include "Participation/Domain/Service/ParticipationDomainService.h"
#include "Authorize/App/Service/AuthorizeAppService.h"
#include "Notifications/App/Service/InboxAppService.h"

class ParticipationService
{
public:
	ParticipationService(
		const AuthorizeAppService& authorizeAppService,
		const BirthdayDomainService& birthdayService,
		const ParticipationDomainService& participationService,
		InboxAppService& inboxService
	);
	std::vector<int> GetGuestBirthdayIds(UserId userId) const;
	std::map<std::string, std::optional<UserId>> GetInvitations(int id) const;
	void Invite(int id, std::string email) const;
	void Accept(int id) const;
	void Create(int id, std::string text) const;
	std::vector<Message> GetParticipationMessages(int id) const;
	bool HasAccess(int id, UserId userId) const;

private:
	const AuthorizeAppService& m_authorizeAppService;
	const BirthdayDomainService& m_birthdayService;
	const ParticipationDomainService& m_participationService;
	InboxAppService& m_inboxService;
};

#endif
