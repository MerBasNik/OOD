//
// Created by Вадим Патрушев on 28.11.2026.
//

#include "Account/App/Service/AccountService.h"

AccountService::AccountService(
	const AccountDomainService& accountDomainService,
	const UserAppService& userAppService,
	const InboxAppService& inboxService)
	: m_accountDomainService(accountDomainService)
	, m_userAppService(userAppService)
	, m_inboxService(inboxService)
{
}

User AccountService::GetCurrent() const
{
	return m_accountDomainService.GetCurrent();
}

void AccountService::Login(const std::string& name, const std::string& password) const
{
	m_accountDomainService.Login(m_userAppService.Authenticate(name, password));
}

User AccountService::Resolve(const std::string& name) const
{
	return m_userAppService.Resolve(name);
}

std::string AccountService::ConfirmedEmail() const
{
	return m_accountDomainService.ConfirmedEmail();
}

std::vector<std::string> AccountService::Inbox() const
{
	const auto user = GetCurrent();
	return m_inboxService.Inbox(user.m_userId);
}

void AccountService::Logout() const
{
	m_accountDomainService.Logout();
}
