//
// Created by Вадим Патрушев on 14.12.2026.
//

#include "UserService.h"

UserService::UserService(SessionRepositoryInterface& session, UserRepositoryInterface& users)
	: m_session(session)
	, m_users(users)
{
}

User UserService::Current() const
{
	auto user = m_session.GetCurrent();
	if (!user)
	{
		throw std::runtime_error("Сначала войдите в аккаунт");
	}
	return *user;
}

User UserService::Resolve(const std::string& login) const
{
	auto user = m_users.Find(login);
	if (!user)
	{
		throw std::invalid_argument("Аккаунт не найден");
	}
	return *user;
}

void UserService::Login(const std::string& login, const std::string& password) const
{
	auto user = m_users.Authenticate(login, password);
	if (!user)
	{
		throw std::invalid_argument("Неверный логин или пароль");
	}
	m_session.SetUser(user);
}

void UserService::Notify(UserId user, std::string message) const
{
	m_users.Notify(user, std::move(message));
}

std::vector<std::string> UserService::Inbox() const
{
	return m_users.Inbox(Current().m_userId);
}

void UserService::Logout() const
{
	m_session.SetUser(std::nullopt);
}
