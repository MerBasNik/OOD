# Лабораторная работа 7. Сервис организации дней рождения

## Сборка и запуск

```sh
cmake -S lw7 -B build/lw7
cmake --build build/lw7
./build/lw7/birthday_service
```

## Команды консоли

| Команда                     | Действие                                                               |
|-----------------------------|------------------------------------------------------------------------|
| `user <имя>`                | Переключиться на учебный аккаунт                                       |
| `events`                    | Показать свои праздники и праздники, к которым получен гостевой доступ |
| `invite <праздник> <почта>` | Пригласить гостя на свой праздник                                      |
| `accept <праздник>`         | Принять приглашение на подтвержденный адрес текущего пользователя      |
| `wishes <праздник>`         | Посмотреть список пожеланий                                            |
| `post <праздник> <текст>`   | Опубликовать сообщение от своего имени                                 |
| `chat <праздник>`           | Прочитать переписку целиком с указанием авторов                        |
| `help`                      | Вывести справку                                                        |

## Тесты

```sh
(cd build/lw7 && ctest --output-on-failure)
```

## Причины отказа

Сервис сообщает о нарушении предметного правила через `std::runtime_error`. Консоль выводит текст
исключения.

- Для операции нужна текущая учетная запись, а сеанс пуст.
- Праздник с указанным номером отсутствует.
- При создании праздника указан занятый номер.
- Пользователь пытается управлять чужим праздником.
- На подтвержденный адрес нет приглашения на выбранный праздник.
- Адрес еще не подтвержден или подтвержденный адрес отличается от адреса приглашения.
- Приглашение уже принято с другого аккаунта.
- Для просмотра пожеланий или участия в переписке у пользователя нет доступа к этому празднику.
- Именинник пытается открыть переписку или написать в чат своего праздника.

## Диаграмма классов

```mermaid
classDiagram
    class Event {
        int m_eventId
        int m_ownerId
        string m_name
        vector~string~ m_wishes
        Rename(actor, name)
        SetWishes(actor, wishes)
    }
    class Participation {
        int m_eventId
        int m_ownerId
        map~string, optional<int>~ m_invitations
        vector~Message~ m_messages
        Invite(actor, address)
        Accept(account, address)
        HasGuestAccess(actor)
        Create(actor, text)
        GetParticipationMessages(actor)
    }
    class Message {
        int m_eventId
        int m_author
        string m_text
    }
    class Account {
        int m_userId
        optional~string~ m_confirmedEmail
    }
    class EventData {
        int m_eventId
        string m_name
    }
    class EventService {
        Create(eventId, name, wishes)
        GetVisibleEvents()
        GetWishes(id)
        Rename(id, name)
        SetWishes(id, wishes)
    }
    class ParticipationService {
        Invite(id, email)
        Accept(id, email)
        Create(id, text)
        GetParticipationMessages(id)
        HasAccess(id, actorId)
    }
    class SessionService {
        SwitchUser(name)
        ConfirmedEmail()
    }
    class Session {
        optional~Account~ m_account
        SetAccount(account)
        Current()
    }
    class EventRepository {
        map~int, Event~ m_events
        Load(eventId)
        Add(event)
        Save(event)
        GetIds()
    }
    class ParticipationRepository {
        map~int, Participation~ m_participation
        Find(eventId)
        Save(participation)
    }
    Participation "1" *-- "*" Message
    Participation ..> Account
    EventService ..> Session
    EventService ..> EventRepository
    EventService ..> ParticipationService
    EventService ..> EventData
    ParticipationService ..> Session
    ParticipationService ..> EventRepository
    ParticipationService ..> ParticipationRepository
    SessionService ..> Session
    SessionService ..> Account
    EventRepository ..> Event
    ParticipationRepository ..> Participation
```
