#include "game.h"

#include <assert.h>

#ifndef UNICODE
#define UNICODE
#endif
#include <windows.h>

static void win32_display_init(Game* game, BITMAPINFO* bitmap_info);
static void win32_update_window(Game* game, HDC device_context, BITMAPINFO* bitmap_info,
                                RECT* client_rect, int x, int y);
static void win32_handle_message(Game* game, BITMAPINFO* bitmap_info, HWND window, UINT message);

LRESULT Wndproc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{
    (void)hPrevInstance;
    (void)pCmdLine;
    (void)nCmdShow;

    WNDCLASS window_class = {0};

    window_class.style = CS_OWNDC | CS_HREDRAW | CS_VREDRAW;
    window_class.lpfnWndProc = Wndproc;
    window_class.hInstance = hInstance;
    // WindowClass.hIcon;
    window_class.lpszClassName = L"WindowClass";

    if (!RegisterClass(&window_class))
    {
        return 1;
    }

    OutputDebugStringA("Window class registered successfully\n");
    HWND window = CreateWindowEx(
        0,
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
        return 1;
    }

    BITMAPINFO bitmap_info = {0};

    Game game;
    game_init(&game);
    win32_display_init(&game, &bitmap_info);

    int x_offset = 0;
    int y_offset = 0;

    MSG msg = {0};
    while (msg.message != WM_QUIT)
    {
        if (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE))
        {
            win32_handle_message(&game, &bitmap_info, window, msg.message);
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        else
        {
            game_render(&game, x_offset, y_offset);

            HDC device_context = GetDC(window);
            RECT client_rect;
            GetClientRect(window, &client_rect);
            win32_update_window(&game, device_context, &bitmap_info, &client_rect, 0, 0);

            ++x_offset;
            ++y_offset;
        }
    }

    return 0;
}

static void win32_display_init(Game* game, BITMAPINFO* bitmap_info)
{
    assert(game);
    assert(bitmap_info);

    if (game->display)
    {
        VirtualFree(game->display, 0, MEM_RELEASE);
    }

    bitmap_info->bmiHeader.biSize = sizeof(bitmap_info->bmiHeader);
    bitmap_info->bmiHeader.biWidth = (LONG)game->display_width;
    bitmap_info->bmiHeader.biHeight = -(LONG)game->display_height;
    bitmap_info->bmiHeader.biPlanes = 1;
    bitmap_info->bmiHeader.biBitCount = 32;
    bitmap_info->bmiHeader.biCompression = BI_RGB;

    const size_t bitmap_memory_size = game->display_width * game->display_height * sizeof(Color);

    game->display = (Color*)VirtualAlloc(NULL,
                                         bitmap_memory_size,
                                         MEM_COMMIT | MEM_RESERVE,
                                         PAGE_READWRITE);
}

static void win32_update_window(
    Game* game, HDC device_context, BITMAPINFO* bitmap_info, RECT* client_rect, int x, int y)
{
    assert(game);
    assert(bitmap_info);
    assert(client_rect);

    int window_width = client_rect->right - client_rect->left;
    int window_height = client_rect->bottom - client_rect->top;
    StretchDIBits(device_context,
                  x, y, window_width, window_height, // Source rectangle
                  0, 0, game->display_width, game->display_height, // Destination rectangle
                  game->display,
                  bitmap_info,
                  DIB_RGB_COLORS,
                  SRCCOPY);
}

static void win32_handle_message(Game* game, BITMAPINFO* bitmap_info, HWND window, UINT message)
{
    assert(game);
    assert(bitmap_info);

    switch (message)
    {
    case WM_SIZE:
        {
            win32_display_init(game, bitmap_info);
        }
        break;
    case WM_PAINT:
        {
            OutputDebugStringA("WM_PAINT\n");
            PAINTSTRUCT paint;
            HDC deviceContext = BeginPaint(window, &paint);

            int x = paint.rcPaint.left;
            int y = paint.rcPaint.top;
            RECT clientRect = {0};
            GetClientRect(window, &clientRect);

            win32_update_window(game, deviceContext, bitmap_info, &clientRect, x, y);

            EndPaint(window, &paint);
        }
        break;
    default: ;
    }
}

LRESULT Wndproc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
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
            OutputDebugStringA("default\n");
            result = DefWindowProc(window, message, wParam, lParam);
        }
    }
    return result;
}
