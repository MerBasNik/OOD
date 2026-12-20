cmake_minimum_required(VERSION 3.16)
project(BirthdayService LANGUAGES CXX)

enable_testing()
find_package(GTest CONFIG REQUIRED)
add_library(birthday
        src/Notifications/App/Service/InboxAppService.cpp
        src/Notifications/Domain/Service/InboxDomainService.cpp
        src/Event/App/Input/CreateBirthdayInput.cpp
        src/Event/Domain/Entity/Birthday.cpp
        src/User/Domain/Service/UserDomainService.cpp
        src/User/App/Service/UserAppService.cpp
        src/Account/Domain/Service/AccountDomainService.cpp
        src/Event/Domain/Service/BirthdayDomainService.cpp
        src/Participation/Domain/Service/ParticipationDomainService.cpp
        src/Notifications/Infrastructure/Repository/InboxRepository.cpp
        src/User/Infrastructure/Repository/UserRepository.cpp
        src/Event/Infrastructure/Repository/BirthdayRepository.cpp
        src/Participation/Infrastructure/Repository/ParticipationRepository.cpp
        src/Account/Infrastructure/Repository/AccountRepository.cpp
        src/Participation/Domain/Entity/Participation.cpp
        src/Account/App/Service/AccountService.cpp
        src/Event/App/Service/BirthdayService.cpp
        src/Event/App/Service/BirthdayQueryService.cpp
        src/Participation/App/Service/ParticipationService.cpp
)
target_compile_features(birthday PUBLIC cxx_std_20)
target_include_directories(birthday PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_executable(birthday_service
        src/main.cpp
        src/Controllers/Controller.cpp
        src/User/Data/MockData.cpp
)
target_link_libraries(birthday_service PRIVATE birthday)

add_executable(birthday_tests tests/BirthdayTests.cpp)
target_link_libraries(birthday_tests PRIVATE birthday GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(birthday_tests)
