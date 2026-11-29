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

Сервис сообщает о нарушении предметного правила через `std::runtime_error`. Консоль выводит текст исключения.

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
        Rename(actor, name)
        SetWishes(actor, wishes)
    }
    class Participation {
        Invite(actor, address)
        Accept(account, address)
        HasGuestAccess(actor)
        Create(actor, text)
        GetParticipationMessages(actor)
    }
    class Message {
        int m_id
        int m_author
        string m_text
    }
    Participation "1" *-- "*" Message
    Participation *-- EventInfo
    Event *-- EventInfo
    class EventInfo {
        int m_eventId
        int m_userId
    }
    ParticipationService ..> Session
    ParticipationService ..> EventRepository
    ParticipationService ..> ParticipationRepository
    ParticipationRepository ..> Participation
    EventService ..> Session
    EventService ..> EventRepository
    EventRepository ..> Event
    EventService ..> ParticipationService
    SessionService ..> Session
```
