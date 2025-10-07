cmake_minimum_required(VERSION 3.8)

project(GoblinDungeon)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


set(SOURCES
    src/main.cpp
    src/Effects.cpp
    src/Enemy.cpp
    src/Hero.cpp
    src/Game.cpp
)

add_executable(GoblinDungeon ${SOURCES})

target_include_directories(GoblinDungeon PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/includes
)

