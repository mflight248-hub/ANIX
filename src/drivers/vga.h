#ifndef VGA_H
#define VGA_H
#include "types.h"

static volatile unsigned short *video_memory = (volatile unsigned short*) 0xB8000;
extern int cursor_column;
extern int cursor_row;
static unsigned short vga_color = 0x0F00;
#define VGA_BLACK         0x0000
#define VGA_BLUE          0x0100
#define VGA_GREEN         0x0200
#define VGA_CYAN          0x0300
#define VGA_RED           0x0400
#define VGA_MAGENTA       0x0500
#define VGA_BROWN         0x0600
#define VGA_LIGHT_GREY    0x0700
#define VGA_DARK_GREY     0x0800
#define VGA_LIGHT_BLUE    0x0900
#define VGA_LIGHT_GREEN   0x0A00
#define VGA_LIGHT_CYAN    0x0B00
#define VGA_LIGHT_RED     0x0C00
#define VGA_LIGHT_MAGENTA 0x0D00
#define VGA_YELLOW        0x0E00
#define VGA_WHITE         0x0F00

static inline void vga_set_colour(unsigned short color) {
    vga_color = color;
}
static inline void reset_colour(void) {
    vga_color = VGA_WHITE;
}
static inline void vga_scroll(void) {
    for (int row = 0; row < 24; row++) {
        for (int col = 0; col < 80; col++) {
            video_memory[(row * 80) + col] = video_memory[((row + 1) * 80) + col];
        }
    }
    for (int col = 0; col < 80; col++) {
        video_memory[(24 * 80) + col] = ' ' | vga_color;
    }
    cursor_row = 24;
}

static inline void print_char(char letter) {
    if (letter == '\n') {
        cursor_column = 0;
        cursor_row++;
    } else if (letter == '\b') {
        if (cursor_column > 0) {
            cursor_column--;
            video_memory[(cursor_row * 80) + cursor_column] = ' ' | vga_color;
        }
    } else {
        if (cursor_row >= 25) {
            vga_scroll();
        }
        int spot = (cursor_row * 80) + cursor_column;
        video_memory[spot] = (unsigned char)letter | vga_color;
        cursor_column++;
    }

    if (cursor_column >= 80) {
        cursor_column = 0;
        cursor_row++;
    }

    if (cursor_row >= 25) {
        vga_scroll();
    }
}

static inline void print_string(const char *str) {
    while (*str) {
        print_char(*str);
        str++;
    }
}

static inline void vga_set_cursor(int column, int row) {
    cursor_column = column;
    cursor_row = row;
}

static inline void vga_clear_screen(void) {
    for (int i = 0; i < 80 * 25; i++) {
        video_memory[i] = ' ' | vga_color;
    }
    cursor_column = 0;
    cursor_row = 0;
}

#endif // VGA_H
