cmake_minimum_required(VERSION 3.16)

project(triad LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 6.0
    GIT_SHALLLOW true
)

FetchContent_MakeAvailable(raylib)

add_executable(triad)
target_sources(triad PRIVATE
    src/main.cpp
    src/game.cpp
    src/cards.cpp
    src/input.cpp
)
target_include_directories(triad PRIVATE include)
