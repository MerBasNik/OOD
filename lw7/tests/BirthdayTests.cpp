//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "App/Input/CreateBirthdayInput.h"
#include "App/Service/BirthdayService.h"
#include "App/Service/BirthdayQueryService.h"
#include "Infrastructure/Repository/AccountRepository.h"
#include "App/Service/ParticipationService.h"
#include "Domain/Types/Account.h"
#include "Infrastructure/Repository/BirthdayRepository.h"
#include "Infrastructure/Repository/ParticipationRepository.h"
#include "Infrastructure/Repository/SessionRepository.h"
#include <gtest/gtest.h>
#include <stdexcept>

const int firstId = 1;
const int secondId = 2;
const Account anna{ 1, "anna@example.com" };
const Account boris{ 2, "boris@example.com" };
const Account vera{ 3, "vera@example.com" };

class BirthdayTest : public ::testing::Test
{
public:
	void InviteUser(const int id, const Account& owner, const Account& guest)
	{
		session.SetAccount(owner);
		participationService.Invite(id, *guest.m_confirmedEmail);
		session.SetAccount(guest);
		participationService.Accept(id, *guest.m_confirmedEmail);
	}

	void PrepareInvitation()
	{
		InviteUser(firstId, anna, vera);
		participationService.Create(firstId, "подарок на др");
		session.SetAccount(anna);
		participationService.Invite(firstId, *boris.m_confirmedEmail);
	}

	void SetUp() override
	{
		session.SetAccount(anna);
		birthdayService.Create(CreateBirthdayInput(firstId, "праздник ани", { "атлас" }));
		session.SetAccount(boris);
		birthdayService.Create(CreateBirthdayInput(secondId, "праздник бориса", { "велосипед" }));
	}
	void CreateBirthday(int id, std::string name, std::vector<std::string> wishes)
	{
		birthdayService.Create(CreateBirthdayInput(id, std::move(name), std::move(wishes)));
	}

	AccountRepository accounts{ { { "anna", anna }, { "boris", boris }, { "vera", vera } } };
	SessionRepository session;
	BirthdayRepository birthdayRepository;
	ParticipationRepository participationRepository;
	AccountDomainService accountDomain{ session, accounts };
	BirthdayDomainService birthdayDomain{ birthdayRepository };
	ParticipationDomainService participationDomain{ participationRepository };
	ParticipationService participationService{ accountDomain, birthdayDomain, participationDomain };
	BirthdayService birthdayService{ accountDomain, birthdayDomain };
	BirthdayQueryService queries{ accountDomain, birthdayDomain, participationDomain };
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
	Account other{ vera.m_userId, vera.m_confirmedEmail };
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

TEST_F(BirthdayTest, ExistsBirthdayCreation)
{
	EXPECT_THROW(CreateBirthday(firstId, "abc", {}), std::runtime_error);
}

TEST_F(BirthdayTest, CreateBirthdayFailed)
{
	session.SetAccount(std::nullopt);
	EXPECT_THROW(CreateBirthday(3, "праздник ивана", {}), std::runtime_error);
}

TEST_F(BirthdayTest, ClosedActionsWhenUnconfirmedEmail)
{
	PrepareInvitation();
	const Account account{ boris.m_userId, std::nullopt };
	session.SetAccount(account);
	EXPECT_THROW(participationService.Accept(firstId, *boris.m_confirmedEmail), std::runtime_error);
	EXPECT_THROW(participationService.GetParticipationMessages(firstId), std::runtime_error);
	EXPECT_THROW(queries.GetWishes(firstId), std::runtime_error);
}

TEST_F(BirthdayTest, ClosedActionsAfterConfirmedWrongEmail)
{
	PrepareInvitation();
	const Account account{ boris.m_userId, "work@example.com" };
	session.SetAccount(account);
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
	session.SetAccount(std::nullopt);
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
	session.SetAccount(anna);
	int missing = 100;
	EXPECT_THROW(participationService.Invite(missing, *vera.m_confirmedEmail), std::runtime_error);
}

TEST_F(BirthdayTest, OrganizerAccess)
{
	session.SetAccount(boris);
	birthdayService.CreateFor(3, "anna", "Сюрприз");
	birthdayService.Rename(3, "Юбилей");
	birthdayService.SetDate(3, "13-12-2027");
	EXPECT_TRUE(queries.GetWishes(3).empty());
	participationService.Create(3, "Подарок");
	EXPECT_THROW(birthdayService.SetWishes(3, { "Книга" }), std::runtime_error);
	session.SetAccount(anna);
	birthdayService.SetWishes(3, { "Книга" });
	session.SetAccount(vera);
	InviteUser(3, boris, vera);
	EXPECT_EQ(queries.GetWishes(3), std::vector<std::string>{ "Книга" });
	participationService.Accept(3, *vera.m_confirmedEmail);
	EXPECT_EQ(accounts.Inbox(boris.m_userId).size(), 1);
}
