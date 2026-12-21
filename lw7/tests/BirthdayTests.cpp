//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Birthday/App/Input/CreateBirthdayInput.h"
#include "Birthday/App/Service/BirthdayQueryService.h"
#include "Birthday/App/Service/BirthdayService.h"
#include "Participation/App/Service/ParticipationService.h"
#include "../src/User/Domain/Entity/User.h"
#include "Birthday/Infrastructure/Repository/BirthdayRepository.h"
#include "Participation/Infrastructure/Repository/ParticipationRepository.h"
#include "Authorize/App/Service/AuthorizeAppService.h"
#include "Authorize/Infrastructure/Repository/AuthorizeRepository.h"
#include "User/App/Service/UserAppService.h"
#include "Notifications/Infrastructure/Repository/InboxRepository.h"
#include "User/Infrastructure/Repository/UserRepository.h"
#include <gtest/gtest.h>
#include <stdexcept>

const int firstId = 1;
const User anna{ 1, "anna@gmail.com", "Анна" };
const User boris{ 2, "boris@gmail.com", "Борис" };
const User vera{ 3, "vera@gmail.com", "Вера" };

class BirthdayTest : public ::testing::Test
{
public:
	void InviteUser(const int id, const User& birthdayBoy, const User& guest)
	{
		authorizeRepository.SetUser(birthdayBoy);
		participationService.Invite(id, guest.m_email);
		authorizeRepository.SetUser(guest);
		participationService.Accept(id);
	}

	void PrepareInvitation()
	{
		InviteUser(firstId, anna, vera);
		participationService.Create(firstId, "подарок на др");
		authorizeRepository.SetUser(anna);
		participationService.Invite(firstId, boris.m_email);
	}

	int firstId, secondId;

	void SetUp() override
	{
		authorizeRepository.SetUser(anna);
		birthdayService.Create(CreateBirthdayInput("праздник ани", { "атлас" }));
		firstId = queries.GetVisibleBirthdays().at(0).m_birthdayId;
		authorizeRepository.SetUser(boris);
		birthdayService.Create(CreateBirthdayInput("праздник бориса", { "велосипед" }));
		secondId = queries.GetVisibleBirthdays().at(0).m_birthdayId;
	}
	void CreateBirthday(std::string name, std::vector<std::string> wishes)
	{
		birthdayService.Create(CreateBirthdayInput(std::move(name), std::move(wishes)));
	}

	UserRepository users{
		{ { "anna", anna }, { "boris", boris }, { "vera", vera } }
	};
	AuthorizeRepository authorizeRepository{ users, { { "anna", "anna" }, { "boris", "boris" }, { "vera", "vera" } } };
	BirthdayRepository birthdayRepository;
	ParticipationRepository participationRepository;
	InboxRepository inbox;
	InboxDomainService inboxDomain{ inbox };
	UserDomainService userDomainService{ users };
	UserAppService userAppService{ userDomainService };
	AuthorizeDomainService authorizeDomainService{ authorizeRepository };
	AuthorizeAppService authorizeAppService{ authorizeDomainService };
	InboxAppService inboxService{ inboxDomain, authorizeAppService };
	BirthdayDomainService birthdayDomain{ birthdayRepository };
	ParticipationDomainService participationDomain{ participationRepository };
	ParticipationService participationService{ authorizeAppService, birthdayDomain, participationDomain, inboxService };
	BirthdayService birthdayService{ userAppService, authorizeAppService, birthdayDomain, inboxService };
	BirthdayQueryService queries{ participationRepository, birthdayRepository, authorizeRepository };
};

TEST(ParticipationDomain, RepeatedInvite)
{
	Participation participation(firstId, anna.m_userId);
	participation.Invite(anna, boris.m_email);
	EXPECT_FALSE(participation.HasGuestAccess(boris.m_userId));
	participation.Accept(boris);
	participation.Invite(anna, boris.m_email);
	participation.Accept(boris);
	EXPECT_TRUE(participation.HasGuestAccess(boris.m_userId));
}

TEST(ParticipationDomain, AcceptByOtherEmail)
{
	Participation participation(firstId, anna.m_userId);
	participation.Invite(anna, boris.m_email);
	EXPECT_THROW(participation.Accept(vera), std::runtime_error);
	EXPECT_FALSE(participation.HasGuestAccess(vera.m_userId));
}

TEST(ParticipationDomain, RepeatedPostsStaySeparate)
{
	Participation participation(firstId, anna.m_userId);
	participation.Invite(anna, boris.m_email);
	participation.Accept(boris);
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
	authorizeRepository.SetUser(std::nullopt);
	EXPECT_THROW(CreateBirthday("праздник ивана", {}), std::runtime_error);
}

TEST_F(BirthdayTest, InvitationDoesNotGrantAccessBeforeAcceptance)
{
	PrepareInvitation();
	authorizeRepository.SetUser(boris);
	EXPECT_THROW(participationService.GetParticipationMessages(firstId), std::runtime_error);
	EXPECT_THROW(queries.GetWishes(firstId), std::runtime_error);
	participationService.Accept(firstId);
	EXPECT_EQ(participationService.GetParticipationMessages(firstId).size(), 1);
}

TEST_F(BirthdayTest, ClosedActionsWhenProfileEmailDoesNotMatchInvitation)
{
	PrepareInvitation();
	const User user{ boris.m_userId, "anton@gmail.com", boris.m_name };
	authorizeRepository.SetUser(user);
	EXPECT_THROW(participationService.Accept(firstId), std::runtime_error);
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
	EXPECT_THROW(participationService.Invite(firstId, vera.m_email), std::runtime_error);
}

TEST_F(BirthdayTest, LoginIsRequire)
{
	InviteUser(firstId, anna, vera);
	participationService.Create(firstId, "привет");
	authorizeRepository.SetUser(std::nullopt);
	EXPECT_THROW(participationService.GetParticipationMessages(firstId), std::runtime_error);
	EXPECT_THROW(participationService.Create(firstId, "иван"), std::runtime_error);
	EXPECT_THROW(participationService.Invite(firstId, boris.m_email), std::runtime_error);
	EXPECT_THROW(participationService.Accept(firstId), std::runtime_error);
	EXPECT_THROW(queries.GetWishes(firstId), std::runtime_error);
	EXPECT_THROW(queries.GetVisibleBirthdays(), std::runtime_error);
	EXPECT_THROW(birthdayService.Rename(firstId, "пока"), std::runtime_error);
	EXPECT_THROW(birthdayService.SetWishes(firstId, {}), std::runtime_error);
}

TEST_F(BirthdayTest, CannotInviteUnexistsBirthday)
{
	authorizeRepository.SetUser(anna);
	int missing = -1;
	EXPECT_THROW(participationService.Invite(missing, vera.m_email), std::runtime_error);
}

TEST_F(BirthdayTest, CreatorUserAccess)
{
	authorizeRepository.SetUser(boris);
	birthdayService.CreateFor("anna", "Сюрприз");
	const int id = queries.GetVisibleBirthdays().back().m_birthdayId;
	birthdayService.Rename(id, "Юбилей");
	birthdayService.SetDate(id, "13-12-2027");
	EXPECT_TRUE(queries.GetWishes(id).empty());
	participationService.Create(id, "Подарок");
	EXPECT_THROW(birthdayService.SetWishes(id, { "Книга" }), std::runtime_error);
	authorizeRepository.SetUser(anna);
	birthdayService.SetWishes(id, { "Книга" });
	authorizeRepository.SetUser(vera);
	InviteUser(id, boris, vera);
	EXPECT_EQ(queries.GetWishes(id), std::vector<std::string>{ "Книга" });
	participationService.Accept(id);
	EXPECT_EQ(inbox.Inbox(boris.m_userId).size(), 1);
}

TEST_F(BirthdayTest, InvitationIsScopedToManagedBirthday)
{
	authorizeRepository.SetUser(anna);
	EXPECT_THROW(participationService.Invite(secondId, vera.m_email), std::runtime_error);
	authorizeRepository.SetUser(boris);
	EXPECT_TRUE(participationService.GetInvitations(secondId).empty());
	InviteUser(firstId, anna, boris);
	participationService.Create(firstId, "Привет");
	EXPECT_TRUE(inboxService.Inbox().empty());
	InviteUser(firstId, anna, vera);
	const auto messages = participationService.GetParticipationMessages(firstId);
	ASSERT_EQ(messages.size(), 1);
	EXPECT_EQ(messages.front().m_authorName, "Борис");
	EXPECT_EQ(messages.front().m_text, "Привет");
	authorizeRepository.SetUser(anna);
	EXPECT_EQ(inboxService.Inbox().size(), 2);
}

TEST_F(BirthdayTest, LoginRequiresValidCredentials)
{
	authorizeAppService.Logout();
	EXPECT_THROW(authorizeAppService.Login("unknown", "anna"), std::invalid_argument);
	EXPECT_THROW(authorizeAppService.Login("anna", "wrong"), std::invalid_argument);
	EXPECT_THROW(authorizeAppService.GetCurrent(), std::runtime_error);
	authorizeAppService.Login("anna", "anna");
	EXPECT_EQ(authorizeAppService.GetCurrent().m_userId, anna.m_userId);
	EXPECT_EQ(authorizeAppService.GetCurrent().m_email, anna.m_email);
	authorizeAppService.Logout();
	EXPECT_THROW(authorizeAppService.GetCurrent(), std::runtime_error);
}

TEST_F(BirthdayTest, InboxFollowsCurrentUser)
{
	authorizeAppService.Logout();
	authorizeAppService.Login("anna", "anna");
	birthdayService.CreateFor("boris", "Юбилей");
	EXPECT_TRUE(inboxService.Inbox().empty());
	authorizeAppService.Logout();
	authorizeAppService.Login("boris", "boris");
	EXPECT_EQ(inboxService.Inbox(), std::vector<std::string>{ "Вас указали именинником: Юбилей" });
	authorizeAppService.Logout();
	EXPECT_THROW(inboxService.Inbox(), std::runtime_error);
}

TEST_F(BirthdayTest, LoginRequiresLogoutBeforeSwitchingUser)
{
	authorizeAppService.Logout();
	authorizeAppService.Login("anna", "anna");
	EXPECT_THROW(authorizeAppService.Login("boris", "boris"), std::runtime_error);
	EXPECT_EQ(authorizeAppService.GetCurrent().m_userId, anna.m_userId);
	EXPECT_EQ(userAppService.Resolve("boris").m_userId, boris.m_userId);
	EXPECT_EQ(queries.GetWishes(firstId), std::vector<std::string>{ "атлас" });
	authorizeAppService.Logout();
	EXPECT_THROW(queries.GetVisibleBirthdays(), std::runtime_error);
	EXPECT_THROW(inboxService.Inbox(), std::runtime_error);
}

TEST(ParticipationDomain, ManagersCannotInviteThemselves)
{
	Participation participation(firstId, anna.m_userId, boris.m_userId);
	EXPECT_THROW(participation.Invite(anna, anna.m_email), std::runtime_error);
	EXPECT_THROW(participation.Invite(boris, boris.m_email), std::runtime_error);
	EXPECT_TRUE(participation.GetInvitations(anna.m_userId).empty());
}

TEST(ParticipationDomain, BirthdayBoyCannotAcceptEvenWhenInvitedByOrganizer)
{
	Participation participation(firstId, anna.m_userId, boris.m_userId);
	participation.Invite(boris, anna.m_email);
	EXPECT_THROW(participation.Accept(anna), std::runtime_error);
	EXPECT_FALSE(participation.GetInvitations(boris.m_userId).at(anna.m_email).has_value());
}

TEST_F(BirthdayTest, BirthdayBoyCanEditWishesInOrder)
{
	authorizeRepository.SetUser(anna);
	birthdayService.AddWish(firstId, "книга");
	birthdayService.AddWish(firstId, "наушники");
	birthdayService.RemoveWish(firstId, 2);
	EXPECT_EQ(queries.GetWishes(firstId), (std::vector<std::string>{ "атлас", "Наушники" }));
	birthdayService.RemoveWish(firstId, 1);
	birthdayService.RemoveWish(firstId, 1);
	EXPECT_TRUE(queries.GetWishes(firstId).empty());
}
