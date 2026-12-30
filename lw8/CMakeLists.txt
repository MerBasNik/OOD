cmake_minimum_required(VERSION 3.20)
project(ArtificialLife LANGUAGES CXX)

enable_testing()
find_package(GTest CONFIG REQUIRED)
find_package(SFML 3 REQUIRED COMPONENTS Graphics)

add_library(life_model
    src/Model/World.cpp
    src/Model/Systems/EnergyAndLifetime.cpp
    src/Model/Systems/Behavior.cpp
    src/Model/Systems/Movement.cpp
    src/Model/Systems/Reproduction.cpp
)
target_compile_features(life_model PUBLIC cxx_std_20)
target_include_directories(life_model PUBLIC src)

add_executable(life src/main.cpp src/Application.cpp src/Rendering.cpp src/Landscape.cpp)
target_link_libraries(life PRIVATE life_model SFML::Graphics)

add_executable(life_benchmark tests/Benchmark.cpp)
target_link_libraries(life_benchmark PRIVATE life_model)

add_executable(life_tests tests/LifeTests.cpp tests/RegistryTests.cpp tests/BonusTests.cpp)
target_link_libraries(life_tests PRIVATE life_model GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(life_tests)
