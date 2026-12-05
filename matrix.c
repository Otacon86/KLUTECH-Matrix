/*
 * KLUTECH-Matrix
 * Author: Otacon86
 * MIT License
 * In Windows 3.11/95/98, use Alt+Enter to toggle the DOS window fullscreen.
 */

#include <dos.h>
#include <conio.h>
#include <i86.h>
#include <stdlib.h>

#define SCREEN_COLS 80
#define SCREEN_ROWS 25
#define MATRIX_ROWS SCREEN_ROWS
#define VIDEO_MEMORY 0xB8000000L
#define ESC_KEY 27

typedef struct {
    int row;
    int speed;
} Column;

static char far *video = (char far *)VIDEO_MEMORY;
static Column columns[SCREEN_COLS];

static void write_cell(int row, int col, unsigned char ch, unsigned char attr)
{
    unsigned int offset;

    offset = (unsigned int)((row * SCREEN_COLS + col) * 2);
    video[offset] = (char)ch;
    video[offset + 1] = (char)attr;
}

static void clear_matrix_area(void)
{
    int row;
    int col;

    for (row = 0; row < MATRIX_ROWS; ++row) {
        for (col = 0; col < SCREEN_COLS; ++col) {
            write_cell(row, col, ' ', 0x02);
        }
    }
}

static void draw_hint(void)
{
    static const char hint[] = "ESC = Beenden";
    int col;
    int start;

    for (col = 0; col < SCREEN_COLS; ++col) {
        write_cell(SCREEN_ROWS - 1, col, ' ', 0x02);
    }

    start = (SCREEN_COLS - (int)(sizeof(hint) - 1)) / 2;
    for (col = 0; hint[col] != '\0'; ++col) {
        write_cell(SCREEN_ROWS - 1, start + col,
                   (unsigned char)hint[col], 0x02);
    }
}

static void init_columns(void)
{
    int col;

    for (col = 0; col < SCREEN_COLS; ++col) {
        columns[col].row = -(rand() % MATRIX_ROWS);
        columns[col].speed = 1 + (rand() % 3);
    }
}

static unsigned char random_symbol(void)
{
    static const unsigned char symbols[] =
        "!\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~";
    return symbols[rand() % (sizeof(symbols) - 1)];
}

static void draw_matrix(void)
{
    int col;
    int row;
    int trail;

    clear_matrix_area();

    for (col = 0; col < SCREEN_COLS; ++col) {
        if (columns[col].row >= 0) {
            trail = 7;
            for (row = columns[col].row; row > columns[col].row - trail; --row) {
                if (row >= 0 && row < MATRIX_ROWS) {
                    if (row == columns[col].row) {
                        write_cell(row, col, random_symbol(), 0x0A);
                    } else {
                        write_cell(row, col, random_symbol(), 0x02);
                    }
                }
            }
        }

        if ((rand() % columns[col].speed) == 0) {
            ++columns[col].row;
        }

        if (columns[col].row - 7 >= MATRIX_ROWS) {
            columns[col].row = -(rand() % MATRIX_ROWS);
            columns[col].speed = 1 + (rand() % 3);
        }
    }
}

int main(void)
{
    struct dostime_t time;

    _dos_gettime(&time);
    srand((unsigned int)(time.second * 1000U + time.hsecond));

    clear_matrix_area();
    draw_hint();
    init_columns();

    for (;;) {
        if (kbhit()) {
            if (getch() == ESC_KEY) {
                clear_matrix_area();
                draw_hint();
                return 0;
            }
        }

        draw_matrix();
        draw_hint();
        delay(55);
    }
}
