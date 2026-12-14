//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_SESSIONREPOSITORY_H
#define OOD_SESSIONREPOSITORY_H

#include "../../Domain/Types/User.h"
#include "Domain/Repository/SessionRepositoryInterface.h"

class SessionRepository : public SessionRepositoryInterface
{
public:
	void SetUser(std::optional<User> user) override;
	std::optional<User> GetCurrent() const override;

private:
	std::optional<User> m_user;
};

#endif // OOD_SESSIONREPOSITORY_H
