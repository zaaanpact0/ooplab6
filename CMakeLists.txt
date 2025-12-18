cmake_minimum_required(VERSION 3.15)
project(DungeonEditor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread")

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(dungeon_editor
    main.cpp
    src/npc/npc.cpp
    src/patterns/visitor.cpp
    src/patterns/observer.cpp
    src/dungeon/dungeon_editor.cpp
)

target_include_directories(dungeon_editor PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(dungeon_editor pthread)

add_executable(dungeon_tests
    tests/test.cpp
    src/npc/npc.cpp
    src/patterns/visitor.cpp
    src/patterns/observer.cpp
    src/dungeon/dungeon_editor.cpp
)

target_include_directories(dungeon_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(dungeon_tests
    pthread
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(dungeon_tests)