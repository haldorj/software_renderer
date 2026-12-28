#include "game.h"
#include <assert.h>

#define FPS 60
#define DISPLAY_WIDTH 800
#define DISPLAY_HEIGHT 600

#define AUDIO_SAMPLE_RATE 44100
static_assert(AUDIO_SAMPLE_RATE % FPS == 0, "Sample rate must be divisible by FPS");
#define AUDIO_CHANNELS 2
#define AUDIO_CAPACITY (AUDIO_SAMPLE_RATE / FPS * AUDIO_CHANNELS)

void game_init(Game* game)
{
    *game = (Game){
        .fps = FPS,
        .display = NULL,
        .display_width = DISPLAY_WIDTH,
        .display_height = DISPLAY_HEIGHT,
        .audio = NULL,
        .audio_sample_rate = AUDIO_SAMPLE_RATE,
        .audio_channels = AUDIO_CHANNELS,
    };
    assert(game != NULL);
}

void game_render(Game* game, int x_offset, int y_offset)
{
    if (!game || !game->display)
    {
        return;
    }

    for (uint32_t row = 0; row < game->display_height; ++row)
    {
        for (uint32_t col = 0; col < game->display_width; ++col)
        {
            size_t pixel = row * DISPLAY_WIDTH + col;
            assert(pixel < (size_t)(DISPLAY_WIDTH * DISPLAY_HEIGHT));
            game->display[pixel] = (Color){
                .r = (uint8_t)(col + x_offset) % 255,
                .g = (uint8_t)(row + y_offset) % 255,
                .b = 0,
                .a = 255,
            };
        }
    }
}
