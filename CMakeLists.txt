cmake_minimum_required(VERSION 3.16)

project(MIND_GAMES)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(MIND_GAMES
    src/main.cpp
    src/menu.cpp
    src/results.cpp
    src/input.cpp
    src/memory.cpp
    src/attention.cpp
    src/logic.cpp
    src/math.cpp
    src/pattern.cpp
)

target_include_directories(MIND_GAMES PRIVATE include)