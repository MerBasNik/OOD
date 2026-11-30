//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "App/EventService.h"
#include "App/ParticipationService.h"
#include "Domain/Types/Account.h"
#include <gtest/gtest.h>
#include <stdexcept>

const int firstId = 1;
const int secondId = 2;
const Account anna{ 1, "anna@example.com" };
const Account boris{ 2, "boris@example.com" };
const Account vera{ 3, "vera@example.com" };

TEST(ParticipationDomain, RepeatedInvite)
{
	Participation participation(firstId, anna.m_userId);
	participation.Invite(anna.m_userId, *boris.m_confirmedEmail);
	EXPECT_FALSE(participation.HasGuestAccess(boris.m_userId));
	participation.Accept(boris, *boris.m_confirmedEmail);
	participation.Invite(anna.m_userId, *boris.m_confirmedEmail);
	participation.Accept(boris, *boris.m_confirmedEmail);
	Account other{ vera.m_userId, boris.m_confirmedEmail };
	EXPECT_THROW(participation.Accept(other, *boris.m_confirmedEmail), std::runtime_error);
	EXPECT_TRUE(participation.HasGuestAccess(boris.m_userId));
	EXPECT_FALSE(participation.HasGuestAccess(vera.m_userId));
}

TEST(ParticipationDomain, RepeatedPostsStaySeparate)
{
	Participation participation(firstId, anna.m_userId);
	participation.Invite(anna.m_userId, *boris.m_confirmedEmail);
	participation.Accept(boris, *boris.m_confirmedEmail);
	participation.Create(boris.m_userId, "торт");
	participation.Create(boris.m_userId, "торт");
	auto snapshot = participation.GetParticipationMessages(boris.m_userId);
	ASSERT_EQ(snapshot.size(), 2);
	snapshot.clear();
	const auto messages = participation.GetParticipationMessages(boris.m_userId);
	ASSERT_EQ(messages.size(), 2);
	EXPECT_EQ(messages[0].m_eventId, firstId);
	EXPECT_EQ(messages[0].m_author, boris.m_userId);
	EXPECT_EQ(messages[1].m_eventId, firstId);
	EXPECT_EQ(messages[1].m_author, boris.m_userId);
}

class Birthday : public ::testing::Test
{
protected:
	Session session;
	EventRepository eventRepository;
	ParticipationRepository participationRepository;
	ParticipationService participationService{ session, eventRepository, participationRepository };
	EventService eventService{ session, eventRepository, participationService };

	void Admit(int id, const Account& owner, const Account& guest)
	{
		session.SetAccount(owner);
		participationService.Invite(id, *guest.m_confirmedEmail);
		session.SetAccount(guest);
		participationService.Accept(id, *guest.m_confirmedEmail);
	}

	void PreparePendingInvitation()
	{
		Admit(firstId, anna, vera);
		participationService.Create(firstId, "книга");
		session.SetAccount(anna);
		participationService.Invite(firstId, *boris.m_confirmedEmail);
	}

	void SetUp() override
	{
		session.SetAccount(anna);
		eventService.Create(firstId, "праздник ани", { "атлас" });
		session.SetAccount(boris);
		eventService.Create(secondId, "праздник бориса", { "велосипед" });
	}
};

TEST_F(Birthday, RejectInvalidEventCreation)
{
	EXPECT_THROW(eventService.Create(firstId, "abc", {}), std::runtime_error);
	session.SetAccount(anna);
	const auto wishes = eventService.GetWishes(firstId);
	ASSERT_EQ(wishes.size(), 1);
	EXPECT_EQ(wishes[0], "атлас");
	session.SetAccount(std::nullopt);
	EXPECT_THROW(eventService.Create(3, "ivan", {}), std::runtime_error);
	const auto ids = eventRepository.GetIds();
	ASSERT_EQ(ids.size(), 2);
	EXPECT_EQ(ids[0], firstId);
	EXPECT_EQ(ids[1], secondId);
}

TEST_F(Birthday, RejectUnconfirmedEmail)
{
	PreparePendingInvitation();
	const Account reader{ boris.m_userId, std::nullopt };
	session.SetAccount(reader);
	EXPECT_THROW(participationService.Accept(firstId, *boris.m_confirmedEmail), std::runtime_error);
	EXPECT_THROW(participationService.GetParticipationMessages(firstId), std::runtime_error);
	EXPECT_THROW(eventService.GetWishes(firstId), std::runtime_error);
}

TEST_F(Birthday, RejectWrongEmail)
{
	PreparePendingInvitation();
	const Account reader{ boris.m_userId, "work@example.com" };
	session.SetAccount(reader);
	EXPECT_THROW(participationService.Accept(firstId, *boris.m_confirmedEmail), std::runtime_error);
	EXPECT_THROW(participationService.GetParticipationMessages(firstId), std::runtime_error);
	EXPECT_THROW(eventService.GetWishes(firstId), std::runtime_error);
}

TEST_F(Birthday, RejectForwardedInvite)
{
	PreparePendingInvitation();
	const Account reader{ 4, "other@example.com" };
	session.SetAccount(reader);
	EXPECT_THROW(participationService.Accept(firstId, *boris.m_confirmedEmail), std::runtime_error);
	EXPECT_THROW(participationService.GetParticipationMessages(firstId), std::runtime_error);
	EXPECT_THROW(eventService.GetWishes(firstId), std::runtime_error);
}

TEST_F(Birthday, AcceptInviteGrantsAccess)
{
	PreparePendingInvitation();
	session.SetAccount(boris);
	EXPECT_THROW(participationService.Create(firstId, "qwer"), std::runtime_error);
	EXPECT_THROW(participationService.GetParticipationMessages(firstId), std::runtime_error);
	EXPECT_THROW(eventService.GetWishes(firstId), std::runtime_error);
	participationService.Accept(firstId, *boris.m_confirmedEmail);
	const auto wishes = eventService.GetWishes(firstId);
	ASSERT_EQ(wishes.size(), 1);
	EXPECT_EQ(wishes[0], "атлас");
	const auto& firstMessages = participationService.GetParticipationMessages(firstId);
	EXPECT_EQ(firstMessages[0].m_eventId, firstId);
	EXPECT_EQ(firstMessages[0].m_author, vera.m_userId);
}

TEST_F(Birthday, GuestAccessIsPerEvent)
{
	Admit(firstId, anna, boris);
	Admit(firstId, anna, vera);
	session.SetAccount(boris);
	participationService.Create(firstId, "привет");
	Admit(secondId, boris, anna);
	participationService.Create(secondId, "hello");
	session.SetAccount(vera);
	const auto& firstMessages = participationService.GetParticipationMessages(firstId);
	EXPECT_EQ(firstMessages[0].m_eventId, firstId);
	EXPECT_EQ(firstMessages[0].m_author, boris.m_userId);
	const auto visible = eventService.GetVisibleEvents();
	EXPECT_EQ(visible[0].m_eventId, firstId);
	EXPECT_EQ(visible[0].m_name, "праздник ани");
	const auto wishes = eventService.GetWishes(firstId);
	EXPECT_EQ(wishes[0], "атлас");
	participationService.Create(firstId, "dinamo");
	EXPECT_THROW(participationService.Accept(secondId, *vera.m_confirmedEmail), std::runtime_error);
	EXPECT_THROW(eventService.GetWishes(secondId), std::runtime_error);
	EXPECT_THROW(participationService.GetParticipationMessages(secondId), std::runtime_error);
	EXPECT_THROW(participationService.Create(secondId, "aaabbb"), std::runtime_error);
	session.SetAccount(anna);
	const auto& secondMessages = participationService.GetParticipationMessages(secondId);
	EXPECT_EQ(secondMessages[0].m_eventId, secondId);
	EXPECT_EQ(secondMessages[0].m_author, anna.m_userId);
}

TEST_F(Birthday, OwnerCannotJoinOwnChat)
{
	Admit(firstId, anna, vera);
	participationService.Create(firstId, "подарок");
	Admit(secondId, boris, anna);
	participationService.Create(secondId, "книга");
	Admit(firstId, anna, anna);
	EXPECT_THROW(participationService.GetParticipationMessages(firstId), std::runtime_error);
	EXPECT_THROW(participationService.Create(firstId, "Hello"), std::runtime_error);
	const auto& secondMessages = participationService.GetParticipationMessages(secondId);
	EXPECT_EQ(secondMessages[0].m_eventId, secondId);
	EXPECT_EQ(secondMessages[0].m_author, anna.m_userId);
	eventService.Rename(firstId, "праздник ани");
	const auto wishes = eventService.GetWishes(firstId);
	EXPECT_EQ(wishes[0], "атлас");
	const auto visible = eventService.GetVisibleEvents();
	ASSERT_FALSE(visible.empty());
	EXPECT_EQ(visible[0].m_name, "праздник ани");
	session.SetAccount(vera);
	const auto& firstMessages = participationService.GetParticipationMessages(firstId);
	EXPECT_EQ(firstMessages[0].m_eventId, firstId);
	EXPECT_EQ(firstMessages[0].m_author, vera.m_userId);
}

TEST_F(Birthday, GuestCannotManageEvent)
{
	Admit(firstId, anna, boris);
	EXPECT_THROW(eventService.SetWishes(firstId, { "авто" }), std::runtime_error);
	EXPECT_THROW(eventService.Rename(firstId, "ddd"), std::runtime_error);
	EXPECT_THROW(participationService.Invite(firstId, *vera.m_confirmedEmail), std::runtime_error);
	const auto wishes = eventService.GetWishes(firstId);
	EXPECT_EQ(wishes[0], "атлас");
	const auto visible = eventService.GetVisibleEvents();
	ASSERT_FALSE(visible.empty());
	EXPECT_EQ(visible[0].m_name, "праздник ани");
	participationService.Create(firstId, "привет");
	const auto& firstMessages = participationService.GetParticipationMessages(firstId);
	EXPECT_EQ(firstMessages[0].m_eventId, firstId);
	EXPECT_EQ(firstMessages[0].m_author, boris.m_userId);
	session.SetAccount(vera);
	EXPECT_THROW(participationService.Accept(firstId, *vera.m_confirmedEmail), std::runtime_error);
}

TEST_F(Birthday, SignInRequired)
{
	Admit(firstId, anna, vera);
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
	session.SetAccount(vera);
	const auto& firstMessages = participationService.GetParticipationMessages(firstId);
	EXPECT_EQ(firstMessages[0].m_eventId, firstId);
	EXPECT_EQ(firstMessages[0].m_author, vera.m_userId);
}

TEST_F(Birthday, CannotInviteToMissingEvent)
{
	session.SetAccount(anna);
	int missing = 99;
	EXPECT_THROW(participationService.Invite(missing, *vera.m_confirmedEmail), std::runtime_error);
	EXPECT_FALSE(participationRepository.Find(missing));
}
