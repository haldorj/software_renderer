#include "game.h"
#include "core/utils.h"
#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

enum
{
    fps = 60,
    display_width = 64,
    display_height = 64,

    audio_channels = 2,
    audio_sample_rate = 44100,
};

typedef struct
{
    int x;
    int y;
} Point;

#define DISPLAY_SIZE (display_width * display_height * sizeof(Color))

#define BLACK (Color){ .r = 0, .g = 0, .b = 0, .a = 255, }
#define WHITE (Color){ .r = 255, .g = 255, .b = 255, .a = 255, }
#define GREEN (Color){ .r = 0, .g = 255, .b = 0, .a = 255, }
#define RED (Color){ .r = 255, .g = 0, .b = 0, .a = 255, }
#define BLUE (Color){ .r = 0, .g = 0, .b = 255, .a = 255, }
#define YELLOW (Color){ .r = 255, .g = 255, .b = 0, .a = 255, }

static_assert(audio_sample_rate % fps == 0, "Sample rate must be divisible by FPS");

static void draw_point(const Game* game, const Point point, const Color color)
{
    if (point.x >= (int)game->display_width || point.x < 0)
    {
        return;
    }
    if (point.y >= (int)game->display_height || point.y < 0)
    {
        return;
    }

    game->display[point.y * display_width + point.x] = color;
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

    int pixel_y = start.y;
    int error = 0;
    for (int pixel_x = start.x; pixel_x <= end.x; ++pixel_x)
    {
        if (steep)
        {
            const Point point = {.x = pixel_y, .y = pixel_x};
            draw_point(game, point, color);
        }
        else
        {
            const Point point = {.x = pixel_x, .y = pixel_y};
            draw_point(game, point, color);
        }

        error += 2 * abs(end.y - start.y);
        pixel_y += (end.y > start.y ? 1 : -1) * (error > end.x - start.x);
        error -= 2 * (end.x - start.x) * (error > end.x - start.x);
    }
}

void game_init(Game* game)
{
    assert(game);

    Arena permanent_storage = {0};
    arena_init(&permanent_storage, 1024 * 1024);
    Color* display = arena_alloc(&permanent_storage, display_width * display_height);
    *game = (Game){
        .permanent_storage = permanent_storage,
        .fps = fps,
        .display = display,
        .display_width = display_width,
        .display_height = display_height,
        .audio = NULL,
        .audio_sample_rate = audio_sample_rate,
        .audio_channels = audio_channels,
    };
}

void game_render(Game* game)
{
    assert(game);

    // Clear screen
    memset(game->display, 0, DISPLAY_SIZE);

    const Point a = {.x = 7, .y = 3};
    const Point b = {.x = 12, .y = 37};
    const Point c = {.x = 62, .y = 53};

    draw_line(game, a, b, BLUE);
    draw_line(game, c, b, GREEN);
    draw_line(game, c, a, RED);

    draw_point(game, a, WHITE);
    draw_point(game, b, WHITE);
    draw_point(game, c, WHITE);
}

void game_shutdown(Game* game)
{
    assert(game);
    arena_destroy(&game->permanent_storage);
}
