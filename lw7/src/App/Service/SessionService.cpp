//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "SessionService.h"
#include <stdexcept>

SessionService::SessionService(const UserService& userService)
	: m_userService(userService)
{
}

void SessionService::Login(const std::string& name, const std::string& password) const
{
	m_userService.Login(name, password);
}

User SessionService::Resolve(const std::string& name) const
{
	return m_userService.Resolve(name);
}

std::string SessionService::ConfirmedEmail() const
{
	const auto user = m_userService.GetCurrent();
	if (!user.m_confirmedEmail)
	{
		throw std::runtime_error("Сначала подтвердите свой адрес электронной почты.");
	}
	return *user.m_confirmedEmail;
}

std::vector<std::string> SessionService::Inbox() const
{
	return m_userService.Inbox();
}

void SessionService::Logout() const
{
	m_userService.Logout();
}
