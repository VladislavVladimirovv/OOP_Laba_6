cmake_minimum_required(VERSION 3.14)
project(OOP_Laba_6)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(main
    src/main.cpp
    src/dungeon_editor.cpp
    src/npc.cpp
    src/observer.cpp
    src/battle_visitor.cpp
    src/factory.cpp
    src/concrete_npcs.cpp
)

target_include_directories(main PRIVATE include)

add_executable(tests
    tests/test_npc.cpp
    tests/test_factory.cpp
    tests/test_observer.cpp
    tests/test_battle_visitor.cpp
    tests/test_dungeon_editor.cpp
    src/npc.cpp
    src/observer.cpp
    src/battle_visitor.cpp
    src/factory.cpp
    src/concrete_npcs.cpp
    src/dungeon_editor.cpp
)

target_include_directories(tests PRIVATE include)

include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG release-1.12.1
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

target_link_libraries(tests
    GTest::gtest
    GTest::gtest_main
    pthread
)

include(GoogleTest)
gtest_discover_tests(tests)