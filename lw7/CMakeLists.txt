cmake_minimum_required(VERSION 3.16)
project(BirthdayService LANGUAGES CXX)

enable_testing()
find_package(GTest CONFIG REQUIRED)
add_library(birthday
        src/Chat/App/Service/ChatAppService.cpp
        src/Chat/Domain/Entity/Chat.cpp
        src/Chat/Domain/Service/ChatDomainService.cpp
        src/Chat/Infrastructure/Repository/ChatRepository.cpp
        src/Authorize/App/Service/AuthorizeAppService.cpp
        src/Authorize/Domain/Service/AuthorizeDomainService.cpp
        src/Authorize/Infrastructure/Repository/AuthorizeRepository.cpp
        src/Notifications/App/Service/NotificationAppService.cpp
        src/Notifications/Domain/Service/NotificationDomainService.cpp
        src/Birthday/App/Input/CreateBirthdayInput.cpp
        src/Birthday/Domain/Entity/Birthday.cpp
        src/User/Domain/Service/UserDomainService.cpp
        src/User/App/Service/UserAppService.cpp
        src/Birthday/Domain/Service/BirthdayDomainService.cpp
        src/Participation/Domain/Service/ParticipationDomainService.cpp
        src/Notifications/Infrastructure/Repository/NotificationRepository.cpp
        src/User/Infrastructure/Repository/UserRepository.cpp
        src/Birthday/Infrastructure/Repository/BirthdayRepository.cpp
        src/Participation/Infrastructure/Repository/ParticipationRepository.cpp
        src/Participation/Domain/Entity/Participation.cpp
        src/Birthday/App/Service/BirthdayService.cpp
        src/Birthday/App/Service/BirthdayQueryService.cpp
        src/Participation/App/Service/ParticipationService.cpp
)
target_compile_features(birthday PUBLIC cxx_std_20)
target_include_directories(birthday PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_executable(birthday_service
        src/main.cpp
        src/Controllers/ChatController.cpp
        src/Authorize/Data/MockPasswords.cpp
        src/Controllers/AuthorizeController.cpp
        src/Controllers/Controllers.cpp
        src/Controllers/NotificationsController.cpp
        src/Controllers/BirthdayController.cpp
        src/Controllers/ParticipationController.cpp
        src/User/Data/MockData.cpp
)
target_link_libraries(birthday_service PRIVATE birthday)

add_executable(birthday_tests tests/BirthdayTests.cpp)
target_link_libraries(birthday_tests PRIVATE birthday GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(birthday_tests)

add_test(NAME Console.SessionAndInvitations
        COMMAND ${CMAKE_COMMAND} -DPROGRAM=$<TARGET_FILE:birthday_service>
        -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/ConsoleSession.cmake)
