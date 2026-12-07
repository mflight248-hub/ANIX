#ifndef KEYBOARD_H
#define KEYBOARD_H
#include "x86.h"
#include "vga.h"
#include <stdbool.h>
#include <stdint.h>

bool command_ready = false;
volatile int shiftPressed = 0;
char buffer[100];
int buffer_index = 0;

static unsigned char keymap[128] = {
  0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b', /* 0 - 14 */
  '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',       /* 15 - 28 */
  0,  'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '#',            /* 29 - 41 */
  0, 0x5C, 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,               /* 42 - 54 */
  '*',   0, ' ',   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,             /* 55 - 67 */
  0,    0,   0,   0,   0,   0, '-',   0,   0,   0, '+',   0,   0,             /* 68 - 80 */
  0,    0,   0,   0,   0,   0, 0x5C                                           
};
static unsigned char shift_keymap[128] = {
  0,  27, '!', '"', 0x9C, '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b', /* 0 - 14 */
  '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',       /* 15 - 28 */
  0,  'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '@', '~',            /* 29 - 41 */
  0,  '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?',   0,             /* 42 - 54 */
  '*',   0, ' ',   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,             /* 55 - 67 */
  0,    0,   0,   0,   0,   0, '-',   0,   0,   0, '+',   0,   0,             /* 68 - 80 */
  0,    0,   0,   0,   0,   0, '\\'     
};
void keyboard_handler(void) {
  char c;
  if (inb(0x64) & 1) {
    unsigned char scancode;
    scancode = inb(0x60);
    if (scancode == 0x2A) {
      shiftPressed = 1;
      return;
    } else if (scancode == 0xAA) {
      shiftPressed = 0;
      return;
    } else if (scancode & 0x80) {
      return;
    }

    if (shiftPressed) {
      c = shift_keymap[scancode];
    } else {
      c = keymap[scancode];
    }

    if (c == 0) {
      return;
    }
    if (c == '\n') {
      command_ready = true;
      buffer[buffer_index] = '\0';
      print_char('\n');
    } else if (c == '\b') {
      if (buffer_index > 0) {
        buffer_index--;
        buffer[buffer_index] = 0;
        print_char('\b');
      }
    } else {
      if (c != 0 && buffer_index < 99) {
        buffer[buffer_index] = c;
        buffer_index++;
        print_char(c);
      }
    }

  } 
}

#endif
