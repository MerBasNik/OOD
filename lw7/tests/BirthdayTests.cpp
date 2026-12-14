//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "App/Input/CreateBirthdayInput.h"
#include "App/Service/BirthdayQueryService.h"
#include "App/Service/BirthdayService.h"
#include "App/Service/ParticipationService.h"
#include "Domain/Types/User.h"
#include "Infrastructure/Repository/BirthdayRepository.h"
#include "Infrastructure/Repository/ParticipationRepository.h"
#include "Infrastructure/Repository/SessionRepository.h"
#include "Infrastructure/Repository/UserRepository.h"
#include <gtest/gtest.h>
#include <stdexcept>

const int firstId = 1;
const int secondId = 2;
const User anna{ 1, "anna@example.com" };
const User boris{ 2, "boris@example.com" };
const User vera{ 3, "vera@example.com" };

class BirthdayTest : public ::testing::Test
{
public:
	void InviteUser(const int id, const User& owner, const User& guest)
	{
		sessionRepository.SetUser(owner);
		participationService.Invite(id, *guest.m_confirmedEmail);
		sessionRepository.SetUser(guest);
		participationService.Accept(id, *guest.m_confirmedEmail);
	}

	void PrepareInvitation()
	{
		InviteUser(firstId, anna, vera);
		participationService.Create(firstId, "подарок на др");
		sessionRepository.SetUser(anna);
		participationService.Invite(firstId, *boris.m_confirmedEmail);
	}

	void SetUp() override
	{
		sessionRepository.SetUser(anna);
		birthdayService.Create(CreateBirthdayInput("праздник ани", { "атлас" }));
		sessionRepository.SetUser(boris);
		birthdayService.Create(CreateBirthdayInput("праздник бориса", { "велосипед" }));
	}
	void CreateBirthday(std::string name, std::vector<std::string> wishes)
	{
		birthdayService.Create(CreateBirthdayInput(std::move(name), std::move(wishes)));
	}

	UserRepository users{ { { "anna", anna }, { "boris", boris }, { "vera", vera } } };
	SessionRepository sessionRepository;
	BirthdayRepository birthdayRepository;
	ParticipationRepository participationRepository;
	UserService userService{ sessionRepository, users };
	BirthdayDomainService birthdayDomain{ birthdayRepository };
	ParticipationDomainService participationDomain{ participationRepository };
	ParticipationService participationService{ userService, birthdayDomain, participationDomain };
	BirthdayService birthdayService{ userService, birthdayDomain };
	BirthdayQueryService queries{ participationRepository, birthdayRepository, sessionRepository };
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
	participation.Create(boris.m_userId, "торт 1");
	participation.Create(boris.m_userId, "торт 2");
	const auto messages = participation.GetParticipationMessages(boris.m_userId);
	ASSERT_EQ(messages.size(), 2);
	EXPECT_EQ(messages[0].m_birthdayId, firstId);
	EXPECT_EQ(messages[0].m_author, boris.m_userId);
	EXPECT_EQ(messages[1].m_birthdayId, firstId);
	EXPECT_EQ(messages[1].m_author, boris.m_userId);
}

TEST_F(BirthdayTest, CreateBirthdayFailed)
{
	sessionRepository.SetUser(std::nullopt);
	EXPECT_THROW(CreateBirthday("праздник ивана", {}), std::runtime_error);
}

TEST_F(BirthdayTest, ClosedActionsWhenUnconfirmedEmail)
{
	PrepareInvitation();
	const User user{ boris.m_userId, std::nullopt };
	sessionRepository.SetUser(user);
	EXPECT_THROW(participationService.Accept(firstId, *boris.m_confirmedEmail), std::runtime_error);
	EXPECT_THROW(participationService.GetParticipationMessages(firstId), std::runtime_error);
	EXPECT_THROW(queries.GetWishes(firstId), std::runtime_error);
}

TEST_F(BirthdayTest, ClosedActionsAfterConfirmedWrongEmail)
{
	PrepareInvitation();
	const User user{ boris.m_userId, "work@example.com" };
	sessionRepository.SetUser(user);
	EXPECT_THROW(participationService.Accept(firstId, *boris.m_confirmedEmail), std::runtime_error);
	EXPECT_THROW(participationService.GetParticipationMessages(firstId), std::runtime_error);
	EXPECT_THROW(queries.GetWishes(firstId), std::runtime_error);
}

TEST_F(BirthdayTest, OwnerCannotJoinOwnChat)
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
	sessionRepository.SetUser(std::nullopt);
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
	sessionRepository.SetUser(anna);
	int missing = 100;
	EXPECT_THROW(participationService.Invite(missing, *vera.m_confirmedEmail), std::runtime_error);
}

TEST_F(BirthdayTest, CreatorUserAccess)
{
	sessionRepository.SetUser(boris);
	birthdayService.CreateFor("anna", "Сюрприз");
	birthdayService.Rename(3, "Юбилей");
	birthdayService.SetDate(3, "13-12-2027");
	EXPECT_TRUE(queries.GetWishes(3).empty());
	participationService.Create(3, "Подарок");
	EXPECT_THROW(birthdayService.SetWishes(3, { "Книга" }), std::runtime_error);
	sessionRepository.SetUser(anna);
	birthdayService.SetWishes(3, { "Книга" });
	sessionRepository.SetUser(vera);
	InviteUser(3, boris, vera);
	EXPECT_EQ(queries.GetWishes(3), std::vector<std::string>{ "Книга" });
	participationService.Accept(3, *vera.m_confirmedEmail);
	EXPECT_EQ(users.Inbox(boris.m_userId).size(), 1);
}
