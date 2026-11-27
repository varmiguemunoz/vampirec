cmake_minimum_required(VERSION 3.22)

project(vampirec LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

add_executable(vampirec
    src/main.c
)

target_link_libraries(vampirec PRIVATE raylib)
