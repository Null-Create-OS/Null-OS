#include "screen.h"
#include "keyboard.h"
#include "commands.h"

void kmain() {
    clear_screen();
    print("Kabbalistic OS\n");
    print("Type 'help' to begin.\n\n");

    char input[128];

    while (1) {
        print("> ");
        read_line(input);
        handle_command(input);
    }
}

__attribute__((section(".multiboot")))
unsigned int multiboot_header[] = {
    0x1BADB002,
    0x0,
    -(0x1BADB002)
};
