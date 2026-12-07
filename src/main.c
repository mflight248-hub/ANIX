#include "vga.h"
#include "x86.h"
#include "keyboard.h"
#include "drivers/speaker.h"
#include "drivers/shell.h"

int cursor_column = 0;
int cursor_row = 0;

void kernel_main(void) {
    __asm__ volatile ("cli"); 
    vga_clear_screen();
    print_string("\\/\\/ E |_ ( 0 /\\/\\ E   T 0   /-\\ |\\| | X\n");
    anix_startup_sound();
    shell_init();
    /*Yes Virginia, it's an infinite loop*/
    while (1) {
        keyboard_handler();
        shell_run();
    }
}
