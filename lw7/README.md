# Лабораторная работа 7. Сервис организации дней рождения

При запуске сеанс пуст. Введите логин и пароль одной командой, например `login anna anna`. Учебные пары:
`anna / anna`, `boris / boris`, `vera / vera`. Команда `logout` завершает сеанс

## Команды консоли

| Команда                     | Действие                                                               |
|-----------------------------|------------------------------------------------------------------------|
| `login <имя>`               | Войти, введя пароль по приглашению                                     |
| `birthdays`                 | Показать свои праздники и праздники, к которым получен гостевой доступ |
| `invite <праздник> <почта>` | Пригласить гостя на свой праздник                                      |
| `accept <праздник>`         | Принять приглашение на подтвержденный адрес текущего пользователя      |
| `wishes <праздник>`         | Посмотреть список пожеланий                                            |
| `post <праздник> <текст>`   | Опубликовать сообщение от своего имени                                 |
| `chat <праздник>`           | Прочитать переписку целиком с указанием авторов                        |
| `help`                      | Вывести справку                                                        |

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
    class Birthday {
        int m_birthdayId
        int m_ownerId
        string m_name
        vector~string~ m_wishes
        Rename(actor, name)
        SetWishes(actor, wishes)
    }
    class Participation {
        int m_birthdayId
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
        int m_birthdayId
        int m_author
        string m_text
    }
    class Account {
        int m_userId
        optional~string~ m_confirmedEmail
    }
    class BirthdayData {
        int m_birthdayId
        string m_name
    }
    class CreateBirthdayInput {
        int m_birthdayId
        string m_name
        vector~string~ m_wishes
    }
    class BirthdayService {
        Create(input)
        GetVisibleBirthdays()
        GetWishes(id)
        Rename(id, name)
        SetWishes(id, wishes)
    }
    class ParticipationService {
        Invite(id, email)
        Accept(id, email)
        Create(id, text)
        GetParticipationMessages(id)
        GetGuestBirthdayIds(actorId)
        HasAccess(id, actorId)
    }
    class SessionService {
        Login(name, password)
        ConfirmedEmail()
    }
    class BirthdayRepositoryInterface {
        GetById(birthdayId)
        GetAll()
        Add(birthday)
        Save(birthday)
    }
    class ParticipationRepositoryInterface {
        Find(birthdayId)
        Save(participation)
    }
    class SessionRepositoryInterface {
        GetCurrent()
        SetAccount(account)
    }
    class BirthdayReadRepositoryInterface {
        GetById(birthdayId)
        GetAll()
    }
    class BirthdayRepository
    class ParticipationRepository
    class SessionRepository
    Participation "1" *-- "*" Message
    Participation ..> Account
    BirthdayService ..> SessionRepositoryInterface
    BirthdayService ..> BirthdayRepositoryInterface
    BirthdayService ..> ParticipationService
    BirthdayService ..> BirthdayData
    BirthdayService ..> CreateBirthdayInput
    ParticipationService ..> SessionRepositoryInterface
    ParticipationService ..> BirthdayReadRepositoryInterface
    ParticipationService ..> ParticipationRepositoryInterface
    SessionService ..> SessionRepositoryInterface
    BirthdayRepository ..|> BirthdayRepositoryInterface
    ParticipationRepository ..|> ParticipationRepositoryInterface
    SessionRepository ..|> SessionRepositoryInterface
```
