#include "game.h"
#include "core/utils.h"
#include <assert.h>
#include <stdio.h>

#ifndef UNICODE
#define UNICODE
#endif
#include <windows.h>

static void win32_set_bitmap_info(BITMAPINFO* bitmap_info, int width, int height);
static void win32_update_window(const Game* game,
                                HDC device_context, const BITMAPINFO* bitmap_info,
                                const RECT* client_rect, int x_dest, int y_dest);
static uint64_t get_time_ms(void);
static LRESULT wndproc(HWND window, UINT message, WPARAM w_param, LPARAM l_param);

int WINAPI wWinMain(const HINSTANCE hInstance,
                    const HINSTANCE hPrevInstance,
                    const PWSTR pCmdLine,
                    const int nCmdShow)
{
    (void)hPrevInstance;
    (void)pCmdLine;
    (void)nCmdShow;

    WNDCLASS window_class = {0};
    window_class.style = CS_OWNDC | CS_HREDRAW | CS_VREDRAW;
    window_class.lpfnWndProc = wndproc;
    window_class.hInstance = hInstance;
    window_class.lpszClassName = L"WindowClass";

    if (!RegisterClass(&window_class))
    {
        OutputDebugStringA("Failed to register window class\n");
        return EXIT_FAILURE;
    }

    const HWND window = CreateWindowEx(0,
                                       window_class.lpszClassName,
                                       L"Game",
                                       WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                                       CW_USEDEFAULT,
                                       CW_USEDEFAULT,
                                       CW_USEDEFAULT,
                                       CW_USEDEFAULT,
                                       NULL,
                                       NULL,
                                       hInstance,
                                       NULL);

    if (!window)
    {
        OutputDebugStringA("Failed to register window class\n");
        return EXIT_FAILURE;
    }

    const uint64_t time_start = get_time_ms();
    Game game;
    game_init(&game);
    const uint64_t time_end = get_time_ms();

    const uint64_t time_diff = time_end - time_start;

    char buffer[64];
    if (snprintf(buffer, sizeof(buffer), "Game init time: %llu ms\n", time_diff))
    {
        OutputDebugStringA(buffer);
    }

    BITMAPINFO bitmap_info = {0};
    win32_set_bitmap_info(&bitmap_info, (int)game.display_width, (int)game.display_height);

    MSG msg = {0};
    while (msg.message != WM_QUIT)
    {
        if (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_PAINT)
            {
                OutputDebugStringA("WM_PAINT\n");
                PAINTSTRUCT paint = {0};
                const HDC device_context = BeginPaint(window, &paint);

                const int client_x = paint.rcPaint.left;
                const int client_y = paint.rcPaint.top;
                RECT client_rect = {0};
                GetClientRect(window, &client_rect);

                win32_update_window(
                    &game, device_context, &bitmap_info, &client_rect, client_x, client_y);
                EndPaint(window, &paint);
            }

            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        else
        {
            game_render(&game);

            HDC device_context = GetDC(window);
            RECT client_rect;
            GetClientRect(window, &client_rect);
            win32_update_window(&game, device_context, &bitmap_info, &client_rect, 0, 0);
        }
    }

    game_shutdown(&game);

    return EXIT_SUCCESS;
}

static void win32_set_bitmap_info(BITMAPINFO* bitmap_info, const int width, const int height)
{
    assert(width > 0);
    assert(height > 0);
    assert(bitmap_info);

    bitmap_info->bmiHeader.biSize = sizeof(bitmap_info->bmiHeader);
    bitmap_info->bmiHeader.biWidth = width;
    bitmap_info->bmiHeader.biHeight = -height;
    bitmap_info->bmiHeader.biPlanes = 1;
    bitmap_info->bmiHeader.biBitCount = sizeof(Color) * CHAR_BIT;
    bitmap_info->bmiHeader.biCompression = BI_RGB;
}

static void win32_update_window(const Game* game,
                                const HDC device_context,
                                const BITMAPINFO* bitmap_info,
                                const RECT* client_rect,
                                const int x_dest,
                                const int y_dest)
{
    assert(game);
    assert(bitmap_info);
    assert(client_rect);

    const int window_width = client_rect->right - client_rect->left;
    const int window_height = client_rect->bottom - client_rect->top;

    for (uint32_t pixel = 0; pixel < game->display_width * game->display_height; ++pixel)
    {
        swap_u8(&game->display[pixel].r, &game->display[pixel].b);
    }

    StretchDIBits(device_context,
                  x_dest, y_dest, window_width, window_height, // Source rectangle
                  0, 0, (int)game->display_width, (int)game->display_height,
                  // Destination rectangle
                  game->display,
                  bitmap_info,
                  DIB_RGB_COLORS,
                  SRCCOPY);
}

static uint64_t get_time_ms(void)
{
    static LARGE_INTEGER frequency = {0};

    if (frequency.QuadPart == 0)
    {
        QueryPerformanceFrequency(&frequency);
    }

    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);

    return (uint64_t)(counter.QuadPart * 1000 / frequency.QuadPart);
}

LRESULT wndproc(const HWND window,
                const UINT message,
                const WPARAM w_param,
                const LPARAM l_param)
{
    LRESULT result = 0;

    switch (message)
    {
    case WM_ACTIVATEAPP:
        {
            OutputDebugStringA("WM_ACTIVATEAPP\n");
        }
        break;
    case WM_DESTROY:
    case WM_CLOSE:
    case WM_QUIT:
        {
            PostQuitMessage(0);
            return 0;
        }
    default:
        {
            //OutputDebugStringA("default\n");
            result = DefWindowProc(window, message, w_param, l_param);
        }
    }
    return result;
}
