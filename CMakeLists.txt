cmake_minimum_required(VERSION 3.22)

project(vampirec LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

add_executable(vampirec
    src/main.c
    src/core/game.c
    src/entities/player.c
    src/entities/enemy.c
    src/systems/spawn.c
    src/systems/collision.c
    src/entities/projectile.c
    src/entities/weapon.c
    src/entities/xp_gem.c
)

target_include_directories(vampirec PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(vampirec PRIVATE raylib)
