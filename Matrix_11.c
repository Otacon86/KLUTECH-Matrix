/*
 * KLUTECH-Matrix - Windows 11 compatible console version
 * Author: Otacon86
 * MIT License
 */

#include <windows.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define APP_NAME "Matrix_11"
#define MATRIX_TRAIL 7
#define ESC_KEY 27
#ifndef CONSOLE_FULLSCREEN_MODE
#define CONSOLE_FULLSCREEN_MODE 1
#endif

typedef struct {
    int row;
    int speed;
} Column;

/* Resolve optional console-window APIs at runtime for legacy Windows. */
typedef HWND (WINAPI *GETCONSOLEWINDOWPROC)(VOID);
typedef BOOL (WINAPI *SETCONSOLEDISPLAYMODEPROC)(HANDLE, DWORD, PCOORD);
typedef BOOL (WINAPI *SHOWWINDOWPROC)(HWND, int);

static void maximize_console(HANDLE output)
{
    HMODULE kernel;
    HMODULE user;
    GETCONSOLEWINDOWPROC get_console_window;
    SETCONSOLEDISPLAYMODEPROC set_display_mode;
    SHOWWINDOWPROC show_window;
    HWND window;
    COORD dimensions;

    kernel = GetModuleHandleA("KERNEL32.DLL");
    user = GetModuleHandleA("USER32.DLL");
    if (user == NULL) {
        user = LoadLibraryA("USER32.DLL");
    }

    get_console_window = NULL;
    set_display_mode = NULL;
    show_window = NULL;
    if (kernel != NULL) {
        get_console_window =
            (GETCONSOLEWINDOWPROC)GetProcAddress(kernel, "GetConsoleWindow");
        set_display_mode = (SETCONSOLEDISPLAYMODEPROC)
            GetProcAddress(kernel, "SetConsoleDisplayMode");
    }
    if (user != NULL) {
        show_window =
            (SHOWWINDOWPROC)GetProcAddress(user, "ShowWindow");
    }

    if (get_console_window != NULL && show_window != NULL) {
        window = get_console_window();
        if (window != NULL) {
            show_window(window, SW_MAXIMIZE);
        }
    }
    if (set_display_mode != NULL) {
        set_display_mode(output, CONSOLE_FULLSCREEN_MODE, &dimensions);
    }
}

static BOOL write_run(HANDLE output, int left, int top, int x, int y,
                      WORD attribute, const char *text, DWORD length)
{
    COORD position;
    DWORD written;

    position.X = (SHORT)(left + x);
    position.Y = (SHORT)(top + y);

    if (!SetConsoleTextAttribute(output, attribute) ||
        !SetConsoleCursorPosition(output, position) ||
        !WriteConsoleA(output, text, length, &written, NULL)) {
        return FALSE;
    }

    return written == length;
}

static BOOL clear_view(HANDLE output, int left, int top, int width, int height,
                       WORD attribute)
{
    int row;

    for (row = 0; row < height; ++row) {
        COORD position;
        DWORD written;

        position.X = (SHORT)left;
        position.Y = (SHORT)(top + row);
        if (!FillConsoleOutputCharacterA(output, ' ', (DWORD)width,
                                         position, &written) ||
            written != (DWORD)width) {
            return FALSE;
        }
        if (!FillConsoleOutputAttribute(output, attribute, (DWORD)width,
                                        position, &written) ||
            written != (DWORD)width) {
            return FALSE;
        }
    }

    return TRUE;
}

static BOOL draw_hint(HANDLE output, int left, int top, int width, int height)
{
    static const char hint[] = "ESC = Beenden";
    DWORD length;
    int x;

    length = (DWORD)(sizeof(hint) - 1);
    if (length > (DWORD)width) {
        length = (DWORD)width;
    }
    x = (width - (int)length) / 2;

    return write_run(output, left, top, x, height - 1, FOREGROUND_GREEN,
                     hint, length);
}

static char random_symbol(void)
{
    static const char symbols[] =
        "!\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~";
    return symbols[rand() % (sizeof(symbols) - 1)];
}

static BOOL draw_frame(HANDLE output, int left, int top, int width,
                       int height, const Column *columns, char *cells)
{
    int matrix_rows;
    int row;
    int col;
    int trail;
    int x;
    int start;
    BOOL bright;
    WORD attribute;

    matrix_rows = height - 1;
    memset(cells, ' ', (size_t)width * (size_t)matrix_rows);

    for (col = 0; col < width; ++col) {
        for (trail = 0; trail < MATRIX_TRAIL; ++trail) {
            row = columns[col].row - trail;
            if (row >= 0 && row < matrix_rows) {
                cells[(size_t)row * (size_t)width + (size_t)col] =
                    random_symbol();
            }
        }
    }

    for (row = 0; row < matrix_rows; ++row) {
        x = 0;
        while (x < width) {
            bright = columns[x].row == row;
            start = x++;
            while (x < width && (columns[x].row == row) == bright) {
                ++x;
            }
            attribute = bright
                ? (FOREGROUND_GREEN | FOREGROUND_INTENSITY)
                : FOREGROUND_GREEN;
            if (!write_run(output, left, top, start, row, attribute,
                           cells + (size_t)row * (size_t)width + (size_t)start,
                           (DWORD)(x - start))) {
                return FALSE;
            }
        }
    }

    return TRUE;
}

int main(void)
{
    HANDLE output;
    CONSOLE_SCREEN_BUFFER_INFO screen;
    CONSOLE_CURSOR_INFO original_cursor;
    CONSOLE_CURSOR_INFO hidden_cursor;
    Column *columns;
    char *cells;
    int width;
    int height;
    int matrix_rows;
    int col;
    int status;
    BOOL cursor_hidden;

    output = GetStdHandle(STD_OUTPUT_HANDLE);
    if (output == NULL || output == INVALID_HANDLE_VALUE) {
        fprintf(stderr, APP_NAME ": requires a Windows console.\n");
        return 1;
    }
    maximize_console(output);
    if (!GetConsoleScreenBufferInfo(output, &screen)) {
        fprintf(stderr, APP_NAME ": requires a Windows console.\n");
        return 1;
    }

    width = (int)screen.srWindow.Right - (int)screen.srWindow.Left + 1;
    height = (int)screen.srWindow.Bottom - (int)screen.srWindow.Top + 1;
    if (width < 1 || height < 2 ||
        !GetConsoleCursorInfo(output, &original_cursor)) {
        fprintf(stderr, APP_NAME ": unable to read console dimensions.\n");
        return 1;
    }

    matrix_rows = height - 1;
    columns = (Column *)malloc((size_t)width * sizeof(Column));
    cells = (char *)malloc((size_t)width * (size_t)matrix_rows);
    if (columns == NULL || cells == NULL) {
        fprintf(stderr, APP_NAME ": not enough memory for the console.\n");
        free(columns);
        free(cells);
        return 1;
    }

    cursor_hidden = FALSE;
    status = 1;
    hidden_cursor = original_cursor;
    hidden_cursor.bVisible = FALSE;
    if (SetConsoleCursorInfo(output, &hidden_cursor)) {
        cursor_hidden = TRUE;
    }

    if (!clear_view(output, screen.srWindow.Left, screen.srWindow.Top,
                    width, height, FOREGROUND_GREEN)) {
        fprintf(stderr, APP_NAME ": unable to initialize the console.\n");
        goto cleanup;
    }

    if (!draw_hint(output, screen.srWindow.Left, screen.srWindow.Top,
                   width, height)) {
        fprintf(stderr, APP_NAME ": unable to draw the exit hint.\n");
        goto cleanup;
    }

    srand((unsigned int)GetTickCount());
    for (col = 0; col < width; ++col) {
        columns[col].row = -(rand() % matrix_rows);
        columns[col].speed = 1 + rand() % 3;
    }

    status = 0;
    for (;;) {
        int key;

        if (_kbhit()) {
            key = _getch();
            if (key == ESC_KEY) {
                break;
            }
        }

        if (!draw_frame(output, screen.srWindow.Left, screen.srWindow.Top,
                        width, height, columns, cells)) {
            fprintf(stderr, APP_NAME ": console output failed.\n");
            status = 1;
            break;
        }

        for (col = 0; col < width; ++col) {
            if (rand() % columns[col].speed == 0) {
                ++columns[col].row;
            }
            if (columns[col].row - MATRIX_TRAIL >= matrix_rows) {
                columns[col].row = -(rand() % matrix_rows);
                columns[col].speed = 1 + rand() % 3;
            }
        }

        Sleep(50);
    }

cleanup:
    clear_view(output, screen.srWindow.Left, screen.srWindow.Top, width,
               height, screen.wAttributes);
    SetConsoleTextAttribute(output, screen.wAttributes);
    SetConsoleCursorPosition(output, screen.dwCursorPosition);
    if (cursor_hidden) {
        SetConsoleCursorInfo(output, &original_cursor);
    }
    free(columns);
    free(cells);
    return status;
}
