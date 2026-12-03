cmake_minimum_required(VERSION 3.16)
project(EyesOfSett LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(EyesOfSett
    src/main.cpp
    src/Game.cpp
    src/Town.cpp
    src/Dungeon.cpp
    src/Combat.cpp
    src/GameUtils.cpp
    src/Loot.cpp
    src/Enemy.cpp
    src/AsciiArt.cpp
    src/characterCreation.cpp
    src/Dice.cpp
    src/Input.cpp
    src/Inventory.cpp
    src/Player.cpp
    src/CharacterTypes.cpp
)

target_include_directories(EyesOfSett PRIVATE include)

if (MSVC)
    target_compile_options(EyesOfSett PRIVATE /W4)
else()
    target_compile_options(EyesOfSett PRIVATE -Wall -Wextra -Wpedantic)
endif()
