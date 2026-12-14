//
// Created by Вадим Патрушев on 14.12.2026.
//

#include "UserService.h"

UserService::UserService(SessionRepositoryInterface& session, UserRepositoryInterface& users)
	: m_sessionRepository(session)
	, m_usersRepository(users)
{
}

User UserService::GetCurrent() const
{
	auto user = m_sessionRepository.GetCurrent();
	if (!user)
	{
		throw std::runtime_error("Сначала войдите в аккаунт");
	}
	return *user;
}

User UserService::Resolve(const std::string& login) const
{
	auto user = m_usersRepository.Find(login);
	if (!user)
	{
		throw std::invalid_argument("аккаунт не найден");
	}
	return *user;
}

void UserService::Login(const std::string& login, const std::string& password) const
{
	auto user = m_usersRepository.Authenticate(login, password);
	if (!user)
	{
		throw std::invalid_argument("неверный логин или пароль");
	}
	m_sessionRepository.SetUser(user);
}

void UserService::Notify(const UserId user, std::string message) const
{
	m_usersRepository.Notify(user, std::move(message));
}

std::vector<std::string> UserService::Inbox() const
{
	return m_usersRepository.Inbox(GetCurrent().m_userId);
}

void UserService::Logout() const
{
	m_sessionRepository.SetUser(std::nullopt);
}
