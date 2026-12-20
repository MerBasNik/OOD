//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Event/App/Input/CreateBirthdayInput.h"
#include "Event/App/Service/BirthdayQueryService.h"
#include "Event/App/Service/BirthdayService.h"
#include "Participation/App/Service/ParticipationService.h"
#include "User/Domain/Types/User.h"
#include "Event/Infrastructure/Repository/BirthdayRepository.h"
#include "Participation/Infrastructure/Repository/ParticipationRepository.h"
#include "Account/App/Service/AccountService.h"
#include "Account/Infrastructure/Repository/AccountRepository.h"
#include "Notifications/Infrastructure/Repository/InboxRepository.h"
#include "User/Infrastructure/Repository/UserRepository.h"
#include <gtest/gtest.h>
#include <stdexcept>

const int firstId = 1;
const User anna{ 1, "anna@example.com", "Анна" };
const User boris{ 2, "boris@example.com", "Борис" };
const User vera{ 3, "vera@example.com", "Вера" };

class BirthdayTest : public ::testing::Test
{
public:
	void InviteUser(const int id, const User& birthdayBoy, const User& guest)
	{
		accountRepository.SetUser(birthdayBoy);
		participationService.Invite(id, *guest.m_confirmedEmail);
		accountRepository.SetUser(guest);
		participationService.Accept(id, *guest.m_confirmedEmail);
	}

	void PrepareInvitation()
	{
		InviteUser(firstId, anna, vera);
		participationService.Create(firstId, "подарок на др");
		accountRepository.SetUser(anna);
		participationService.Invite(firstId, *boris.m_confirmedEmail);
	}

	int firstId, secondId;

	void SetUp() override
	{
		accountRepository.SetUser(anna);
		birthdayService.Create(CreateBirthdayInput("праздник ани", { "атлас" }));
		firstId = queries.GetVisibleBirthdays().at(0).m_birthdayId;
		accountRepository.SetUser(boris);
		birthdayService.Create(CreateBirthdayInput("праздник бориса", { "велосипед" }));
		secondId = queries.GetVisibleBirthdays().at(0).m_birthdayId;
	}
	void CreateBirthday(std::string name, std::vector<std::string> wishes)
	{
		birthdayService.Create(CreateBirthdayInput(std::move(name), std::move(wishes)));
	}

	UserRepository users{ { { "anna", anna }, { "boris", boris }, { "vera", vera } } };
	AccountRepository accountRepository;
	BirthdayRepository birthdayRepository;
	ParticipationRepository participationRepository;
	InboxRepository inbox;
	InboxDomainService inboxDomain{ inbox };
	InboxAppService inboxService{ inboxDomain };
	UserDomainService userDomainService{ users };
	UserAppService userAppService{ userDomainService };
	AccountDomainService accountDomainService{ accountRepository };
	AccountService accountService{ accountDomainService, userAppService, inboxService };
	BirthdayDomainService birthdayDomain{ birthdayRepository };
	ParticipationDomainService participationDomain{ participationRepository };
	ParticipationService participationService{ accountService, birthdayDomain, participationDomain, inboxService };
	BirthdayService birthdayService{ accountService, birthdayDomain, inboxService };
	BirthdayQueryService queries{ participationRepository, birthdayRepository, accountRepository };
};

TEST(ParticipationDomain, RepeatedInvite)
{
	Participation participation(firstId, anna.m_userId);
	participation.Invite(anna.m_userId, *boris.m_confirmedEmail);
	EXPECT_FALSE(participation.HasGuestAccess(boris.m_userId));
	participation.Accept(boris, *boris.m_confirmedEmail);
	participation.Invite(anna.m_userId, *boris.m_confirmedEmail);
	participation.Accept(boris, *boris.m_confirmedEmail);
	EXPECT_TRUE(participation.HasGuestAccess(boris.m_userId));
}

TEST(ParticipationDomain, AcceptByOtherEmail)
{
	Participation participation(firstId, anna.m_userId);
	participation.Invite(anna.m_userId, *boris.m_confirmedEmail);
	User other{ vera.m_userId, vera.m_confirmedEmail };
	EXPECT_THROW(participation.Accept(other, *vera.m_confirmedEmail), std::runtime_error);
	EXPECT_FALSE(participation.HasGuestAccess(vera.m_userId));
}

TEST(ParticipationDomain, RepeatedPostsStaySeparate)
{
	Participation participation(firstId, anna.m_userId);
	participation.Invite(anna.m_userId, *boris.m_confirmedEmail);
	participation.Accept(boris, *boris.m_confirmedEmail);
	participation.Create(boris, "торт 1");
	participation.Create(boris, "торт 2");
	const auto messages = participation.GetParticipationMessages(boris.m_userId);
	ASSERT_EQ(messages.size(), 2);
	EXPECT_EQ(messages[0].m_birthdayId, firstId);
	EXPECT_EQ(messages[0].m_author, boris.m_userId);
	EXPECT_EQ(messages[1].m_birthdayId, firstId);
	EXPECT_EQ(messages[1].m_author, boris.m_userId);
}

TEST_F(BirthdayTest, CreateBirthdayFailed)
{
	accountRepository.SetUser(std::nullopt);
	EXPECT_THROW(CreateBirthday("праздник ивана", {}), std::runtime_error);
}

TEST_F(BirthdayTest, ClosedActionsWhenUnconfirmedEmail)
{
	PrepareInvitation();
	const User user{ boris.m_userId, std::nullopt };
	accountRepository.SetUser(user);
	EXPECT_THROW(participationService.Accept(firstId, *boris.m_confirmedEmail), std::runtime_error);
	EXPECT_THROW(participationService.GetParticipationMessages(firstId), std::runtime_error);
	EXPECT_THROW(queries.GetWishes(firstId), std::runtime_error);
}

TEST_F(BirthdayTest, ClosedActionsAfterConfirmedWrongEmail)
{
	PrepareInvitation();
	const User user{ boris.m_userId, "work@example.com" };
	accountRepository.SetUser(user);
	EXPECT_THROW(participationService.Accept(firstId, *boris.m_confirmedEmail), std::runtime_error);
	EXPECT_THROW(participationService.GetParticipationMessages(firstId), std::runtime_error);
	EXPECT_THROW(queries.GetWishes(firstId), std::runtime_error);
}

TEST_F(BirthdayTest, BirthdayBoyCannotJoinOwnChat)
{
	InviteUser(firstId, anna, vera);
	participationService.Create(firstId, "подарок");
	InviteUser(secondId, boris, anna);
	participationService.Create(secondId, "книга");
	EXPECT_THROW(InviteUser(firstId, anna, anna), std::runtime_error);
	EXPECT_THROW(participationService.GetParticipationMessages(firstId), std::runtime_error);
	EXPECT_THROW(participationService.Create(firstId, "Hello"), std::runtime_error);
}

TEST_F(BirthdayTest, GuestCannotManageBirthday)
{
	InviteUser(firstId, anna, boris);
	EXPECT_THROW(birthdayService.SetWishes(firstId, { "авто" }), std::runtime_error);
	EXPECT_THROW(birthdayService.Rename(firstId, "ddd"), std::runtime_error);
	EXPECT_THROW(participationService.Invite(firstId, *vera.m_confirmedEmail), std::runtime_error);
}

TEST_F(BirthdayTest, LoginIsRequire)
{
	InviteUser(firstId, anna, vera);
	participationService.Create(firstId, "привет");
	accountRepository.SetUser(std::nullopt);
	EXPECT_THROW(participationService.GetParticipationMessages(firstId), std::runtime_error);
	EXPECT_THROW(participationService.Create(firstId, "иван"), std::runtime_error);
	EXPECT_THROW(participationService.Invite(firstId, *boris.m_confirmedEmail), std::runtime_error);
	EXPECT_THROW(participationService.Accept(firstId, *vera.m_confirmedEmail), std::runtime_error);
	EXPECT_THROW(queries.GetWishes(firstId), std::runtime_error);
	EXPECT_THROW(queries.GetVisibleBirthdays(), std::runtime_error);
	EXPECT_THROW(birthdayService.Rename(firstId, "пока"), std::runtime_error);
	EXPECT_THROW(birthdayService.SetWishes(firstId, {}), std::runtime_error);
}

TEST_F(BirthdayTest, CannotInviteUnexistsBirthday)
{
	accountRepository.SetUser(anna);
	int missing = -1;
	EXPECT_THROW(participationService.Invite(missing, *vera.m_confirmedEmail), std::runtime_error);
}

TEST_F(BirthdayTest, CreatorUserAccess)
{
	accountRepository.SetUser(boris);
	birthdayService.CreateFor("anna", "Сюрприз");
	const int id = queries.GetVisibleBirthdays().back().m_birthdayId;
	birthdayService.Rename(id, "Юбилей");
	birthdayService.SetDate(id, "13-12-2027");
	EXPECT_TRUE(queries.GetWishes(id).empty());
	participationService.Create(id, "Подарок");
	EXPECT_THROW(birthdayService.SetWishes(id, { "Книга" }), std::runtime_error);
	accountRepository.SetUser(anna);
	birthdayService.SetWishes(id, { "Книга" });
	accountRepository.SetUser(vera);
	InviteUser(id, boris, vera);
	EXPECT_EQ(queries.GetWishes(id), std::vector<std::string>{ "Книга" });
	participationService.Accept(id, *vera.m_confirmedEmail);
	EXPECT_EQ(inbox.Inbox(boris.m_userId).size(), 1);
}

TEST_F(BirthdayTest, InvitationIsScopedToManagedBirthday)
{
	accountRepository.SetUser(anna);
	EXPECT_THROW(participationService.Invite(secondId, *vera.m_confirmedEmail), std::runtime_error);
	accountRepository.SetUser(boris);
	EXPECT_TRUE(participationService.GetInvitations(secondId).empty());
	InviteUser(firstId, anna, boris);
	participationService.Create(firstId, "Привет");
	EXPECT_TRUE(accountService.Inbox().empty());
	InviteUser(firstId, anna, vera);
	const auto messages = participationService.GetParticipationMessages(firstId);
	ASSERT_EQ(messages.size(), 1);
	EXPECT_EQ(messages.front().m_authorName, "Борис");
	EXPECT_EQ(messages.front().m_text, "Привет");
	accountRepository.SetUser(anna);
	EXPECT_EQ(accountService.Inbox().size(), 2);
}
