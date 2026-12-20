# Лабораторная работа 7. Сервис организации дней рождения

При запуске сеанс пуст. Введите логин и пароль одной командой, например `login anna anna`. Учебные
пары:
`anna / anna`, `boris / boris`, `vera / vera`. Команда `logout` завершает сеанс

## Команды консоли

| Команда                     | Действие                                                               |
|-----------------------------|------------------------------------------------------------------------|
| `login <имя> <пароль>`      | Войти в аккаунт                                                        |
| `birthdays`                 | Показать свои праздники и праздники, к которым получен гостевой доступ |
| `invite <праздник> <почта>` | Пригласить гостя на свой праздник                                      |
| `accept <праздник>`         | Принять приглашение на подтвержденный адрес текущего пользователя      |
| `wishes <праздник>`         | Посмотреть список пожеланий                                            |
| `post <праздник> <текст>`   | Опубликовать сообщение от своего имени                                 |
| `chat <праздник>`           | Прочитать переписку целиком с указанием авторов                        |
| `create <логин> <название>` | Создать праздник для выбранного именинника                             |
| `date <номер> <дд-мм-гггг>` | Указать дату                                                           |
| `people <номер>`            | Показать приглашённых и участников                                     |
| `inbox`                     | Прочитать свои уведомления                                             |
| `logout`                    | Выйти из аккаунта                                                      |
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

## Пользователи и аккаунты

- `src/User` хранит данные пользователей, ищет их по логину и проверяет пароль.
- `src/Account` отвечает за вход, выход и получение текущего пользователя.

## Диаграмма компонентов

Стрелка идёт от вызывающего компонента к его зависимости. Пунктиром показано чтение
через репозитории. В `main.cpp` создаются сервисы и репозитории в памяти.
Перед запуском консоли `MockData` задаёт пользователей, пароли и два праздника.

```mermaid
flowchart TB
    CLI["Controllers · команды консоли"]
    subgraph Event["Event · мероприятия"]
        Commands["BirthdayService"]
        Queries["BirthdayQueryService"]
        Events["BirthdayDomainService"]
        Store["BirthdayRepository"]
        Commands --> Events --> Store
        Queries -.-> Store
    end
    Guests["Participation · приглашения и чат"]
    Account["Account · текущий пользователь"]
    Users["User · поиск и проверка пароля"]
    Inbox["Notifications · личные уведомления"]
    CLI --> Commands
    CLI --> Queries
    CLI --> Guests
    CLI --> Account
    Guests -->|получить праздник| Events
    Guests --> Account
    Commands --> Account
    Queries -.->|ParticipationRepository| Guests
    Queries -.->|AccountRepository| Account
    Account --> Users
    Account -->|прочитать| Inbox
    Commands -->|уведомить именинника| Inbox
    Guests -->|уведомить организатора| Inbox
```

[Карта контекстов](birthday-service.md#карта-контекстов) показывает, какие данные передают компоненты.

## Диаграмма классов

### Предметная модель

`Birthday` и `Participation` связаны номером праздника. До первой записи об участии
объект `Participation` может отсутствовать в репозитории. В приглашениях каждому адресу
соответствует пустое значение или идентификатор принявшего приглашение пользователя.

```mermaid
classDiagram
    class Birthday {
        -int m_birthdayId
        -UserId m_organizerId
        -UserId m_birthdayBoyId
        -string m_name
        -string m_date
        -vector~string~ m_wishes
        +CanManage(user) bool
        +IsBirthdayBoy(userId) bool
        +SetWishes(userId, wishes)
        +SetDate(user, date)
        +Rename(userId, name)
    }
    class Participation {
        -int m_birthdayId
        -UserId m_organizerId
        -UserId m_birthdayBoyId
        -map m_invitations
        +Invite(userId, email)
        +Accept(user, email) bool
        +HasGuestAccess(userId) bool
        +Create(author, text)
        +GetParticipationMessages(userId)
    }
    class User {
        +UserId m_userId
        +optional~string~ m_confirmedEmail
        +string m_name
    }
    class Message {
        +int m_birthdayId
        +UserId m_author
        +string m_authorName
        +string m_text
    }
    Birthday "1" -- "0..1" Participation : m_birthdayId
    Participation "1" *-- "0..*" Message : m_messages
    Participation ..> User : Accept, Create
    Message "0..*" --> "1" User : m_author
```

### Сервисы и запросы

`BirthdayQueryService` получает полные интерфейсы трёх репозиториев и использует
их методы чтения. Остальные прикладные сервисы обращаются к данным через доменные сервисы.

```mermaid
classDiagram
    BirthdayService ..> CreateBirthdayInput : Create
    BirthdayService --> BirthdayDomainService
    BirthdayService --> AccountService
    BirthdayService --> InboxAppService
    ParticipationService --> BirthdayDomainService
    ParticipationService --> ParticipationDomainService
    ParticipationService --> AccountService
    ParticipationService --> InboxAppService
    AccountService --> UserAppService
    AccountService --> AccountDomainService
    AccountService --> InboxAppService
    UserAppService --> UserDomainService
    InboxAppService --> InboxDomainService
    BirthdayQueryService ..> BirthdayData : GetVisibleBirthdays
    BirthdayQueryService --> BirthdayRepositoryInterface
    BirthdayQueryService --> ParticipationRepositoryInterface
    BirthdayQueryService --> AccountRepositoryInterface
```

### Доменные сервисы и репозитории

Сплошная стрелка с треугольником обозначает наследование интерфейсов,
пунктирная с треугольником — реализацию интерфейса репозиторием.

```mermaid
classDiagram
    direction LR
    BirthdayDomainService --> BirthdayRepositoryInterface
    BirthdayRepository ..|> BirthdayRepositoryInterface
    BirthdayRepositoryInterface --|> BirthdayReadRepositoryInterface
    BirthdayReadRepositoryInterface ..> Birthday
    ParticipationDomainService --> ParticipationRepositoryInterface
    ParticipationRepository ..|> ParticipationRepositoryInterface
    ParticipationRepositoryInterface --|> ParticipationReadRepositoryInterface
    ParticipationReadRepositoryInterface ..> Participation
    AccountDomainService --> AccountRepositoryInterface
    AccountRepository ..|> AccountRepositoryInterface
    AccountRepositoryInterface --|> AccountReadRepositoryInterface
    AccountReadRepositoryInterface ..> User
    UserDomainService --> UserRepositoryInterface
    UserRepository ..|> UserRepositoryInterface
    UserRepositoryInterface ..> User
    InboxDomainService --> InboxRepositoryInterface
    InboxRepository ..|> InboxRepositoryInterface
```
