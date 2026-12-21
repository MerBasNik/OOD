# Лабораторная работа 7. Сервис организации дней рождения

При запуске сеанс пуст. Введите логин и пароль одной командой, например `login anna anna`. Учебные
пары:
`anna / anna`, `boris / boris`, `vera / vera`. Команда `logout` завершает сеанс

## Команды консоли

| Команда                        | Действие                                              |
|--------------------------------|-------------------------------------------------------|
| `login <логин> <пароль>`       | Войти после завершения предыдущего сеанса             |
| `logout`                       | Завершить сеанс                                       |
| `show_name`                    | Показать имя вошедшего пользователя                   |
| `create <логин> <название>`    | Создать праздник для указанного именинника            |
| `date <номер> <дд-мм-гггг>`    | Установить дату праздника                             |
| `birthdays`                    | Показать номера, названия и даты доступных праздников |
| `addWish <номер> <текст>`      | Добавить пожелание в конец списка                     |
| `removeWish <номер> <позиция>` | Удалить пожелание по номеру в списке                  |
| `wishes <номер>`               | Показать пронумерованный список пожеланий             |
| `people <номер>`               | Показать адреса и статусы приглашений                 |
| `invite <номер> <почта>`       | Пригласить другого человека по почте                  |
| `accept <номер>`               | Принять приглашение на адрес из профиля               |
| `post <номер> <текст>`         | Написать в чат от своего имени                        |
| `chat <номер>`                 | Прочитать переписку с именами авторов                 |
| `inbox`                        | Прочитать личные уведомления                          |
| `help`                         | Вывести справку                                       |

## Причины отказа

Сервис сообщает о нарушении предметного правила через `std::runtime_error`. Консоль выводит текст
исключения.

## Пользователи и вход в систему

В `User` хранятся профили пользователей. `UserRepository` ищет профиль по логину.
В `Authorize` сервис `AuthorizeDomainService` управляет входом и выходом.
`AuthorizeRepository` проверяет учебный пароль, находит профиль через `UserRepositoryInterface`
и хранит текущего пользователя до выхода. Для смены пользователя сначала выполните `logout`.

Команды `login`, `logout` и `show_name` обрабатывает `AuthorizeController`.
Метод `GetCurrentUserName()` выводит имя из результата `AuthorizeAppService.GetCurrent()`.
У контекста `User` нет консольного контроллера. Его сервис нужен для выбора именинника по логину.

## Диаграмма компонентов

Стрелка идёт от вызывающего компонента к его зависимости. Пунктиром показано чтение
через репозитории. В `main.cpp` создаются сервисы и репозитории в памяти.
Перед запуском консоли `MockData` задаёт пользователей и два праздника, а `MockPasswords` — учебные
пароли.

```mermaid
flowchart TB
    Main["main · чтение строки"] --> CLI["Run · выбор команды"]
    CLI -->|help| Help["Help · справка"]
    CLI -->|login, logout, show_name| AC["AuthorizeController"]
    CLI -->|inbox| NC["NotificationsController"]
    CLI -->|create, date, birthdays, wishes, addWish, removeWish| BC["BirthdayController"]
    CLI -->|people, invite, accept| PC["ParticipationController"]
    subgraph Birthday["Birthday · мероприятия"]
        Commands["BirthdayService"]
        Queries["BirthdayQueryService"]
        Birthdays["BirthdayDomainService"]
        Store["BirthdayRepository"]
        Commands --> Birthdays --> Store
        Queries -.-> Store
    end
    CLI -->|post, chat| CC["ChatController"]
    CC --> Chat["Chat · переписка"]
    Chat -->|проверка доступа| Guests["Participation · приглашения и доступ"]
    Users["User · профили"]
    Auth["Authorize · аутентификация"]
    Inbox["Notifications · личные уведомления"]
    BC --> Commands
    BC --> Queries
    PC --> Guests
    AC --> Auth
    Auth -.->|поиск профиля при входе| Users
    NC --> Inbox
    Inbox -->|текущий пользователь| Auth
    Guests -->|получить праздник| Birthdays
    Guests --> Auth
    Commands --> Auth
    Commands -->|выбор именинника| Users
    Queries -.->|ParticipationRepository| Guests
    Queries -.->|AuthorizeRepository| Auth
    Commands -->|уведомить именинника| Inbox
    Guests -->|уведомить организатора| Inbox
```

[Карта контекстов](birthday-service.md#карта-контекстов) показывает, какие данные передают
компоненты.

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
        +AddWish(userId, wish)
        +RemoveWish(userId, number)
        +SetDate(user, date)
        +Rename(userId, name)
    }
    class Participation {
        -int m_birthdayId
        -UserId m_organizerId
        -UserId m_birthdayBoyId
        -map m_invitations
        +GetInvitations(userId)
        +Invite(sender, email)
        +Accept(user) bool
        +HasGuestAccess(userId) bool
        +RequireChatAccess(userId)
    }
    class Chat {
        -int m_birthdayId
        -vector~Message~ m_messages
        +Post(author, text)
        +GetMessages()
    }
    class User {
        +UserId m_userId
        +string m_email
        +string m_name
    }
    class Message {
        +int m_birthdayId
        +UserId m_author
        +string m_authorName
        +string m_text
    }
    Birthday "0..*" --> "1" User: m_organizerId
    Birthday "0..*" --> "1" User: m_birthdayBoyId
    Birthday "1" -- "0..1" Participation: m_birthdayId
    Birthday "1" -- "0..1" Chat : m_birthdayId
    Chat "1" *-- "0..*" Message : m_messages
    Participation ..> User : Invite, Accept
    Chat ..> User : Post
    Message "0..*" --> "1" User: m_author
```

### Доступ к чату

Перед каждой командой `post` или `chat` сервис `ChatAppService` вызывает
`ParticipationService::RequireChatAccess`. Сервис проверяет текущего пользователя и его роль
на выбранном празднике. При отправке сообщения проверенный пользователь становится автором.
`ChatRepository` хранит отдельную переписку для каждого номера праздника.
Чтение до первой публикации возвращает пустой список.

### Сервисы и запросы

`BirthdayQueryService` читает данные мероприятий и участия через их репозитории.
Текущего пользователя он получает через `GetCurrent()` интерфейса
`AuthorizeReadRepositoryInterface`. Остальные прикладные сервисы обращаются к данным через доменные
сервисы.

```mermaid
classDiagram
    class AuthorizeAppService {
        +Login(login, password)
        +Logout()
        +GetCurrent() User
    }
    class UserAppService {
        +Resolve(login) User
    }
    class InboxAppService {
        +Notify(user, message)
        +Inbox()
    }
    BirthdayService ..> CreateBirthdayInput: Create
    BirthdayService --> BirthdayDomainService
    BirthdayService --> UserAppService
    BirthdayService --> AuthorizeAppService
    BirthdayService --> InboxAppService
    ChatController --> ChatAppService
    ChatAppService --> ParticipationService : RequireChatAccess
    ChatAppService --> ChatDomainService
    ParticipationService --> BirthdayDomainService
    ParticipationService --> ParticipationDomainService
    ParticipationService --> AuthorizeAppService
    ParticipationService --> InboxAppService
    UserAppService --> UserDomainService
    InboxAppService --> AuthorizeAppService
    AuthorizeAppService --> AuthorizeDomainService
    InboxAppService --> InboxDomainService
    BirthdayQueryService ..> BirthdayData: GetVisibleBirthdays
    BirthdayQueryService --> BirthdayRepositoryInterface
    BirthdayQueryService --> ParticipationRepositoryInterface
    BirthdayQueryService --> AuthorizeReadRepositoryInterface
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
    ChatDomainService --> ChatRepositoryInterface
    ChatRepository ..|> ChatRepositoryInterface
    ChatRepositoryInterface ..> Chat
    ParticipationDomainService --> ParticipationRepositoryInterface
    ParticipationRepository ..|> ParticipationRepositoryInterface
    ParticipationRepositoryInterface --|> ParticipationReadRepositoryInterface
    ParticipationReadRepositoryInterface ..> Participation
    AuthorizeDomainService --> AuthorizeRepositoryInterface
    AuthorizeRepository ..|> AuthorizeRepositoryInterface
    AuthorizeRepositoryInterface --|> AuthorizeReadRepositoryInterface
    AuthorizeReadRepositoryInterface ..> User
    AuthorizeRepository --> UserRepositoryInterface
    UserDomainService --> UserRepositoryInterface
    UserRepository ..|> UserRepositoryInterface
    UserRepositoryInterface ..> User
    InboxDomainService --> InboxRepositoryInterface
    InboxRepository ..|> InboxRepositoryInterface
```
