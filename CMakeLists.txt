cmake_minimum_required(VERSION 3.15)
project(list C)

set(CMAKE_C_STANDARD 11)

# Usa a raylib instalada; se não achar, baixa e compila automaticamente
find_package(raylib 5.5 QUIET)
if (NOT raylib_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
    )
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(raylib)
endif()

file(GLOB SRCS src/*.c)
add_executable(list ${SRCS})
target_link_libraries(list raylib)
target_include_directories(list PRIVATE include)