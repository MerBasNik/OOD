//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "SessionService.h"
#include <stdexcept>

SessionService::SessionService(SessionRepositoryInterface& session, const AccountRepositoryInterface& accounts)
	: m_session(session)
	, m_accounts(accounts)
{
}

void SessionService::SwitchUser(const std::string& name) const
{
	m_session.SetAccount(Resolve(name));
}

Account SessionService::Resolve(const std::string& name) const
{
	const auto found = m_accounts.Find(name);
	if (!found)
	{
		throw std::invalid_argument("Выберите anna, boris или vera.");
	}
	return *found;
}

std::string SessionService::ConfirmedEmail() const
{
	const auto actorOpt = m_session.GetCurrent();
	const auto account = VerifyAccount(actorOpt);
	if (!account.m_confirmedEmail)
	{
		throw std::runtime_error("Сначала подтвердите свой адрес электронной почты.");
	}
	return *account.m_confirmedEmail;
}

std::vector<std::string> SessionService::Inbox() const
{
	const auto actorOpt = m_session.GetCurrent();
	const auto actor = VerifyAccount(actorOpt);
	return m_accounts.Inbox(actor.m_userId);
}

Account SessionService::VerifyAccount(const std::optional<Account> &account) const
{
	if (!account)
	{
		throw std::runtime_error("Сначала войдите в аккаунт");
	}
	return *account;
}

Birthday SessionService::VerifyEvent(const std::optional<Birthday> &event) const
{
	if (!event)
	{
		throw std::runtime_error("Праздник с таким номером не найден");
	}
	return *event;
}