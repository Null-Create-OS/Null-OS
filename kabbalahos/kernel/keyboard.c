#include "keyboard.h"
#include "screen.h"

unsigned char keymap[128] = {
    0, 27, '1','2','3','4','5','6','7','8','9','0','-','=', '\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',
    0,'a','s','d','f','g','h','j','k','l',';','\'','`',
    0,'\\','z','x','c','v','b','n','m',',','.','/',
};

static inline unsigned char inb(unsigned short port) {
    unsigned char result;
    asm volatile ("inb %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}

char get_key() {
    while (!(inb(0x64) & 1));
    return keymap[inb(0x60)];
}

void read_line(char* buffer) {
    int i = 0;
    while (1) {
        char c = get_key();
        if (c == '\n') {
            buffer[i] = 0;
            put_char('\n');
            return;
        }
        if (c == '\b' && i > 0) {
            i--;
            put_char('\b');
            put_char(' ');
            put_char('\b');
            continue;
        }
        buffer[i++] = c;
        put_char(c);
    }
}
