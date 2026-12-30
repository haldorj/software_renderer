#include "game.h"
#include "utils.h"
#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>

enum Display
{
    fps = 60,
    width = 128,
    height = 128,
};

enum Audio
{
    channels = 2,
    sample_rate = 44100,
};

typedef struct
{
    int x;
    int y;
} Point;

#define BLACK (Color){ .r = 0, .g = 0, .b = 0, .a = 255, }
#define WHITE (Color){ .r = 255, .g = 255, .b = 255, .a = 255, }
#define GREEN (Color){ .r = 0, .g = 255, .b = 0, .a = 255, }
#define RED (Color){ .r = 255, .g = 0, .b = 0, .a = 255, }
#define BLUE (Color){ .r = 0, .g = 0, .b = 255, .a = 255, }
#define YELLOW (Color){ .r = 255, .g = 255, .b = 0, .a = 255, }

static_assert(sample_rate % fps == 0, "Sample rate must be divisible by FPS");

static void draw_point(const Game* game, const Point point, const Color color)
{
    if (point.x >= (int)game->display_width)
    {
        return;
    }
    if (point.y >= (int)game->display_height)
    {
        return;
    }

    game->display[point.y * width + point.x] = color;
}

static void draw_line(const Game* game, Point start, Point end, const Color color)
{
    const bool steep = abs(start.x - end.x) < abs(start.y - end.y);
    if (steep)
    {
        swap_int(&start.x, &start.y);
        swap_int(&end.x, &end.y);
    }
    
    if (start.x > end.x)
    {
        swap_int(&start.x, &end.x);
        swap_int(&start.y, &end.y);
    }
    
    for (int x = start.x; x <= end.x; ++x)
    {
        const float t = (x - start.x) / (float)(end.x - start.x);
        const int y = (int)roundf(start.y + (end.y - start.y) * t);
        
        if (steep)
        {
            const Point point = {.x = y, .y = x};
            draw_point(game, point, color);
        }
        else
        {
            const Point point = {.x = x, .y = y};
            draw_point(game, point, color);
        }
    }
}

void game_init(Game* game)
{
    assert(game);
    const size_t display_size = (size_t)width * height * sizeof(Color);

    *game = (Game){
        .fps = fps,
        .display = (Color*)malloc(display_size),
        .display_width = width,
        .display_height = height,
        .audio = NULL,
        .audio_sample_rate = sample_rate,
        .audio_channels = channels,
    };
}

void game_render(Game* game)
{
    assert(game);

    // Clear screen:
    for (uint32_t pixel = 0; pixel < (uint32_t)(width * height); ++pixel)
    {
        game->display[pixel] = BLACK;
    }

    const Point a = {.x = 7, .y = 3};
    const Point b = {.x = 12, .y = 37};
    const Point c = {.x = 62, .y = 53};

    draw_line(game, a, b, BLUE);
    draw_line(game, c, b, GREEN);
    draw_line(game, c, a, YELLOW);
    
    draw_point(game, a, WHITE);
    draw_point(game, b, WHITE);
    draw_point(game, c, WHITE);
}

void game_shutdown(Game* game)
{
    assert(game);

    if (game->display)
    {
        free(game->display);
    }
}
