#include "commands.h"
#include "screen.h"
#include "keyboard.h"
#include "string.h"

void handle_command(char* cmd) {
    if (strcmp(cmd, "help") == 0)
        cmd_help();
    else if (strcmp(cmd, "tree") == 0)
        cmd_tree();
    else if (strcmp(cmd, "clear") == 0)
        clear_screen();
    else if (strcmp(cmd, "sephirot") == 0)
        cmd_sephirot();
    else if (strncmp(cmd, "gematria ", 10) == 0)
        cmd_gematria(cmd + 10);
    else if (strcmp(cmd, "meditate") == 0)
        cmd_meditate();
    else
        print("Unknown command\n");
}

void cmd_help() { }
void cmd_tree() { }
void cmd_sephirot() { }
void cmd_meditate() { }
void cmd_gematria(char* word) { }
