cmake_minimum_required(VERSION 3.16)
project(BirthdayService LANGUAGES CXX)

enable_testing()
find_package(GTest CONFIG REQUIRED)
add_library(birthday
        src/App/Input/CreateBirthdayInput.cpp
        src/Domain/Entity/Birthday.cpp
        src/Domain/Service/AccountDomainService.cpp
        src/Domain/Service/BirthdayDomainService.cpp
        src/Domain/Service/ParticipationDomainService.cpp
        src/Infrastructure/Repository/AccountRepository.cpp
        src/Infrastructure/Repository/BirthdayRepository.cpp
        src/Infrastructure/Repository/ParticipationRepository.cpp
        src/Infrastructure/Repository/SessionRepository.cpp
        src/Domain/Entity/Participation.cpp
        src/App/Service/SessionService.cpp
        src/App/Service/BirthdayService.cpp
        src/App/Service/BirthdayQueryService.cpp
        src/App/Service/ParticipationService.cpp
)
target_compile_features(birthday PUBLIC cxx_std_20)
target_include_directories(birthday PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_executable(birthday_service
        src/main.cpp
        src/Infrastructure/Controller.cpp
        src/Domain/MockData.cpp
)
target_link_libraries(birthday_service PRIVATE birthday)

add_executable(birthday_tests tests/BirthdayTests.cpp)
target_link_libraries(birthday_tests PRIVATE birthday GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(birthday_tests)
