//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_PARTICIPATIONREPOSITORY_H
#define OOD_PARTICIPATIONREPOSITORY_H

#include "../Domain/Participation.h"

class ParticipationRepository
{
public:
	std::optional<Participation> Find(int id) const;
	void Save(const Participation& participation);

private:
	std::map<int, Participation> m_participation;
};

#endif // OOD_PARTICIPATIONREPOSITORY_H
