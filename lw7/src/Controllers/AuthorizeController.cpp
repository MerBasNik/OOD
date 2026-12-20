//
// Created by Вадим Патрушев on 20.12.2026.
//

#include "Controllers/AuthorizeController.h"
#include "Controllers/CommandInput.h"
#include <iostream>

AuthorizeController::AuthorizeController(const AuthorizeAppService& service)
	: m_service(service)
{
}

void AuthorizeController::Login(std::istream& args) const
{
	const auto login = ReadArgument<std::string>(args);
	const auto password = ReadArgument<std::string>(args);
	m_service.Login(login, password);
	std::cout << "Текущий пользователь: " << login << std::endl;
}

void AuthorizeController::Logout() const
{
	m_service.Logout();
	std::cout << "Выход из аккаунта " << std::endl;
}

void AuthorizeController::GetCurrentUserName() const
{
	std::cout << m_service.GetCurrent().m_name << std::endl;
}
