//
// Created by Вадим Патрушев on 14.12.2026.
//

#include "User/Domain/Service/UserDomainService.h"
#include <stdexcept>

UserDomainService::UserDomainService(UserRepositoryInterface& users)
	: m_usersRepository(users)
{
}

User UserDomainService::Resolve(const std::string& login) const
{
	auto user = m_usersRepository.Find(login);
	if (!user)
	{
		throw std::invalid_argument("аккаунт не найден");
	}
	return *user;
}

User UserDomainService::Authenticate(const std::string& login, const std::string& password) const
{
	auto user = m_usersRepository.Authenticate(login, password);
	if (!user)
	{
		throw std::invalid_argument("неверный логин или пароль");
	}
	return *user;
}
