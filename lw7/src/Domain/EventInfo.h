//
// Created by Вадим Патрушев on 28.11.2026.
//

#ifndef OOD_EVENTINFO_H
#define OOD_EVENTINFO_H

class EventInfo
{
public:
	EventInfo(int id, int celebrant);
	int GetId() const;
	bool IsOwner(int actor) const;
	void RequireOwner(int actor) const;

private:
	int m_eventId;
	int m_userId;
};

#endif // OOD_EVENTINFO_H
