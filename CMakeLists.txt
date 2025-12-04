cmake_minimum_required(VERSION 3.15)
project(DungeonEditor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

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

add_executable(simple_tests
    tests/test.cpp
    src/npc/npc.cpp
    src/patterns/visitor.cpp
    src/patterns/observer.cpp
    src/dungeon/dungeon_editor.cpp
)

target_include_directories(simple_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)