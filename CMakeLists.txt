cmake_minimum_required(VERSION 3.22)

project(vampirec LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

add_executable(vampirec
    src/main.c
    src/core/game.c
    src/core/assets.c
    src/core/sprite.c
    src/entities/player.c
    src/entities/enemy.c
    src/systems/collision.c
    src/entities/projectile.c
    src/entities/weapon.c
    src/entities/xp_gem.c
    src/systems/xp.c
    src/ui/hud.c
    src/ui/title.c
    src/ui/gameover.c
    src/gameplay/upgrades.c
    src/gameplay/levelup.c
    src/entities/enemy_types.c
    src/systems/wave.c
    src/systems/effects.c
    src/ui/ui.c
)

target_include_directories(vampirec PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_options(vampirec PRIVATE -Wall -Wextra)

target_link_libraries(vampirec PRIVATE raylib m)

# Copy assets next to the executable; main.c changes to that directory at startup.
add_custom_command(TARGET vampirec POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets $<TARGET_FILE_DIR:vampirec>/assets
    COMMENT "Copying assets"
)

# --- Code formatting (clang-format) ---
find_program(CLANG_FORMAT_EXECUTABLE
    NAMES clang-format clang-format-23 clang-format-22 clang-format-21
    HINTS /opt/homebrew/bin /usr/local/bin /usr/bin
)

if(CLANG_FORMAT_EXECUTABLE)
    file(GLOB_RECURSE VAMPIREC_FORMAT_SOURCES
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h"
    )

    add_custom_target(format
        COMMAND ${CLANG_FORMAT_EXECUTABLE} -i ${VAMPIREC_FORMAT_SOURCES}
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Formatting C sources with clang-format (${CLANG_FORMAT_EXECUTABLE})"
        VERBATIM
    )

    add_custom_target(format-check
        COMMAND ${CLANG_FORMAT_EXECUTABLE} --dry-run --Werror ${VAMPIREC_FORMAT_SOURCES}
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Checking C sources formatting with clang-format"
        VERBATIM
    )
else()
    message(WARNING "clang-format not found: 'format' and 'format-check' targets will be unavailable. Install it (e.g. 'brew install clang-format').")
endif()
