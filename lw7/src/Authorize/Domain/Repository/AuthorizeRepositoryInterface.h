//
// Created by Вадим Патрушев on 20.12.2026.
//

#ifndef OOD_AUTHORIZEREPOSITORYINTERFACE_H
#define OOD_AUTHORIZEREPOSITORYINTERFACE_H

#include "Authorize/Domain/Repository/AuthorizeReadRepositoryInterface.h"

// TODO нужен ли отдельный контекст для авторизации? или можно перенести в контекст юзера?
class AuthorizeRepositoryInterface : public AuthorizeReadRepositoryInterface
{
public:
	virtual std::optional<User> Authenticate(const std::string& login, const std::string& password) const = 0;
	virtual void SetUser(std::optional<User> user) = 0;
};

#endif // OOD_AUTHORIZEREPOSITORYINTERFACE_H
