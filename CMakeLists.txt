cmake_minimum_required(VERSION 4.2.0)

project(game C)

add_executable(game
    src/game.c
    src/game.h
    src/main.c
	src/core/arena.h
    src/core/utils.h
)

target_compile_options(game PRIVATE
    /W4
    /WX
    /TC
)

target_link_options(game PRIVATE
    /INCREMENTAL:NO
    /OPT:REF
    /SUBSYSTEM:WINDOWS
)

target_link_libraries(game PRIVATE
    user32
    gdi32
    winmm
)
