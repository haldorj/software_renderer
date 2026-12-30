#ifndef GAME_H
#define GAME_H

#include "core/arena.h"
#include <stdint.h>

typedef struct
{
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
} Color;

typedef struct
{
    Arena permanent_storage;
    
    uint32_t fps;

    Color* display;
    uint32_t display_width;
    uint32_t display_height;

    int16_t* audio;
    uint32_t audio_sample_rate;
    uint32_t audio_channels;
} Game;

void game_init(Game* game);
void game_render(Game* game);
void game_shutdown(Game* game);

#endif
