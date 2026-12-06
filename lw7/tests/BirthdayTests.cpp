//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "App/Input/CreateEventInput.h"
#include "App/Service/EventService.h"
#include "App/Service/ParticipationService.h"
#include "Domain/Types/Account.h"
#include "Infrastructure/Repository/EventRepository.h"
#include "Infrastructure/Repository/ParticipationRepository.h"
#include "Infrastructure/Repository/SessionRepository.h"
#include <gtest/gtest.h>
#include <stdexcept>

const int firstId = 1;
const int secondId = 2;
const Account anna{ 1, "anna@example.com" };
const Account boris{ 2, "boris@example.com" };
const Account vera{ 3, "vera@example.com" };

class Birthday : public ::testing::Test
{
public:
	void InviteUser(int id, const Account& owner, const Account& guest)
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
		eventService.Create(CreateEventInput(firstId, "праздник ани", { "атлас" }));
		session.SetAccount(boris);
		eventService.Create(CreateEventInput(secondId, "праздник бориса", { "велосипед" }));
	}
	void CreateEvent(int id, std::string name, std::vector<std::string> wishes)
	{
		eventService.Create(CreateEventInput(id, std::move(name), std::move(wishes)));
	}

	SessionRepository session;
	EventRepository eventRepository;
	ParticipationRepository participationRepository;
	ParticipationService participationService{ session, eventRepository, participationRepository };
	EventService eventService{ session, eventRepository, participationService };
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
	EXPECT_EQ(messages[0].m_eventId, firstId);
	EXPECT_EQ(messages[0].m_author, boris.m_userId);
	EXPECT_EQ(messages[1].m_eventId, firstId);
	EXPECT_EQ(messages[1].m_author, boris.m_userId);
}

TEST_F(Birthday, ExistsEventCreation)
{
	EXPECT_THROW(CreateEvent(firstId, "abc", {}), std::runtime_error);
}

TEST_F(Birthday, CreateEventFailed)
{
	session.SetAccount(std::nullopt);
	EXPECT_THROW(CreateEvent(3, "праздник ивана", {}), std::runtime_error);
}

TEST_F(Birthday, ClosedActionsWhenUnconfirmedEmail)
{
	PrepareInvitation();
	const Account account{ boris.m_userId, std::nullopt };
	session.SetAccount(account);
	EXPECT_THROW(participationService.Accept(firstId, *boris.m_confirmedEmail), std::runtime_error);
	EXPECT_THROW(participationService.GetParticipationMessages(firstId), std::runtime_error);
	EXPECT_THROW(eventService.GetWishes(firstId), std::runtime_error);
}

TEST_F(Birthday, ClosedActionsAfterConfirmedWrongEmail)
{
	PrepareInvitation();
	const Account account{ boris.m_userId, "work@example.com" };
	session.SetAccount(account);
	EXPECT_THROW(participationService.Accept(firstId, *boris.m_confirmedEmail), std::runtime_error);
	EXPECT_THROW(participationService.GetParticipationMessages(firstId), std::runtime_error);
	EXPECT_THROW(eventService.GetWishes(firstId), std::runtime_error);
}

TEST_F(Birthday, OwnerCannotJoinOwnChat)
{
	InviteUser(firstId, anna, vera);
	participationService.Create(firstId, "подарок");
	InviteUser(secondId, boris, anna);
	participationService.Create(secondId, "книга");
	EXPECT_THROW(InviteUser(firstId, anna, anna), std::runtime_error);
	EXPECT_THROW(participationService.GetParticipationMessages(firstId), std::runtime_error);
	EXPECT_THROW(participationService.Create(firstId, "Hello"), std::runtime_error);
}

TEST_F(Birthday, GuestCannotManageEvent)
{
	InviteUser(firstId, anna, boris);
	EXPECT_THROW(eventService.SetWishes(firstId, { "авто" }), std::runtime_error);
	EXPECT_THROW(eventService.Rename(firstId, "ddd"), std::runtime_error);
	EXPECT_THROW(participationService.Invite(firstId, *vera.m_confirmedEmail), std::runtime_error);
}

TEST_F(Birthday, LoginIsRequire)
{
	InviteUser(firstId, anna, vera);
	participationService.Create(firstId, "привет");
	session.SetAccount(std::nullopt);
	EXPECT_THROW(participationService.GetParticipationMessages(firstId), std::runtime_error);
	EXPECT_THROW(participationService.Create(firstId, "иван"), std::runtime_error);
	EXPECT_THROW(participationService.Invite(firstId, *boris.m_confirmedEmail), std::runtime_error);
	EXPECT_THROW(participationService.Accept(firstId, *vera.m_confirmedEmail), std::runtime_error);
	EXPECT_THROW(eventService.GetWishes(firstId), std::runtime_error);
	EXPECT_THROW(eventService.GetVisibleEvents(), std::runtime_error);
	EXPECT_THROW(eventService.Rename(firstId, "пока"), std::runtime_error);
	EXPECT_THROW(eventService.SetWishes(firstId, {}), std::runtime_error);
}

TEST_F(Birthday, CannotInviteUnexistsEvent)
{
	session.SetAccount(anna);
	int missing = 100;
	EXPECT_THROW(participationService.Invite(missing, *vera.m_confirmedEmail), std::runtime_error);
}
