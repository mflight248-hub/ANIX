#ifndef SHELL_H
#define SHELL_H

#include <stdbool.h>
#include "vga.h"
#include "keyboard.h"
#include "string.h"
#include "x86.h"

#define SHELL_NAME "NYASH"
#define SHELL_VERSION "0.1"
#define SHELL_ABBR "Not Your Average SHell"
#define SHELL_SECRET "ofofofoffofofofofofofofoforifjhndjkefvc; ,mnbvjheh"

bool root = false;

void shell_print_prompt(void) {
    if (root == true) {
        vga_set_colour(VGA_RED);
        print_string("# ");
    } else {
        vga_set_colour(VGA_GREEN);
        print_string("$ ");
    }
    reset_colour();
}

void shell_init(void) {
    print_string(SHELL_NAME " v" SHELL_VERSION "\n");
    print_string("Type 'help' for available commands\n");
    shell_print_prompt();
}

void shell_execute(const char *command) {
    if (strcmp(command, "") == 0) {
        return;
    } else if (strcmp(command, "help") == 0) {
        vga_set_colour(VGA_GREEN);
        print_string("=============================\n");
        print_string("     Available commands:     \n");
        print_string("=============================\n\n");
        print_string("help      - Displays this message\n");
        print_string("clear     - Clears the screen\n");
        print_string("reboot    - Reboots your PC or VM\n");
        print_string("sysfetch  - Shows system information\n");
        print_string("whoami    - Shows your current privileges and who you are\n");
        print_string("su        - Turns you into root\n");
        print_string("exit      - Exits root mode back to normal user\n\n");
        print_string("More commands coming soon!\n");
        reset_colour();
    } else if (strcmp(command, "clear") == 0) {
        vga_clear_screen();
    } else if (strcmp(command, "reboot") == 0) {
        outb(0x64, 0xFE);
    } else if (strcmp(command, "sysfetch") == 0) {
        vga_set_colour(VGA_LIGHT_BLUE);
        print_string("\n");
        print_string("       /\\\\         OS:       ANIX v0.1 (Bare Metal)\n");
        print_string("      /  \\\\        Kernel:   ANX Custom Monolithic kernel\n");
        print_string("     / /\\ \\\\      Shell:    " SHELL_NAME " v" SHELL_VERSION " (" SHELL_ABBR ")\n");
        print_string("    / ____ \\\\      Arch:     x86\n");
        print_string("   /_/    \\_\\\\    Coded in: C | Assembly | NASM | GCC | LD\n");
        print_string("     [ Anix ]                                             \n");
        print_string("\n");
        reset_colour();
    } else if (strcmp(command, "whoami") == 0) {
        if (root == true) {
            print_string("root\n");
        } else {
            print_string("user\n");
        }
    } else if (strcmp(command, "su") == 0) {
        root = true;
        vga_set_colour(VGA_RED);
        print_string("You are now root!\n");
        reset_colour();
    } else if (strcmp(command, "exit") == 0) {
        if (root == true) {
            root = false;
            print_string("Exited root mode.\n");
        } else {
            print_string("You are already a normal user.\n");
        }
    } else {
        vga_set_colour(VGA_RED);
        print_string("That command doesn't make sense. Try another one or type 'help'.\n");
        anix_error_sound();
        reset_colour();
    }
}

void shell_run(void) {
    if (command_ready == true) {
        buffer[buffer_index] = '\0';

        print_string("\n");
        shell_execute(buffer);

        command_ready = false;
        buffer_index = 0;

        shell_print_prompt();
    }
}

#endif
