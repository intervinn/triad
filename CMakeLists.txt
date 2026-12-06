cmake_minimum_required(VERSION 3.16)

project(triad LANGUAGES CXX)

set(CMAKE_COLOR_DIAGNOSTICS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 6.0
    GIT_SHALLOW true
)

FetchContent_MakeAvailable(raylib)

add_executable(triad)
target_sources(triad PRIVATE
    src/main.cpp
    src/game.cpp
    src/cards.cpp
    src/input.cpp
    src/menu.cpp
)

target_include_directories(triad PRIVATE ./src ./gen)
target_link_libraries(triad PRIVATE raylib)

add_custom_command(
TARGET ${PROJECT_NAME} POST_BUILD
COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/resources $<TARGET_FILE_DIR:${PROJECT_NAME}>/resources
)