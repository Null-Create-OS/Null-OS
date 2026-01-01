#include <stdint.h>

#define SERIAL_PORT 0x3F8

void serial_init() {
    // Disable interrupts
    __asm__ volatile("outb %0, %1" : : "a"((uint8_t)0x00), "Nd"((uint16_t)(SERIAL_PORT + 1)));
    // Enable DLAB
    __asm__ volatile("outb %0, %1" : : "a"((uint8_t)0x80), "Nd"((uint16_t)(SERIAL_PORT + 3)));
    // Set divisor to 3 (38400 baud)
    __asm__ volatile("outb %0, %1" : : "a"((uint8_t)0x03), "Nd"((uint16_t)SERIAL_PORT));
    __asm__ volatile("outb %0, %1" : : "a"((uint8_t)0x00), "Nd"((uint16_t)(SERIAL_PORT + 1)));
    // 8 bits, no parity, one stop bit
    __asm__ volatile("outb %0, %1" : : "a"((uint8_t)0x03), "Nd"((uint16_t)(SERIAL_PORT + 3)));
}

void serial_putchar(char c) {
    __asm__ volatile("outb %0, %1" : : "a"(c), "Nd"((uint16_t)SERIAL_PORT));
}

void serial_writestring(const char* str) {
    while (*str) {
        serial_putchar(*str++);
    }
}

void kernel_main(void) {
    serial_init();
    serial_writestring("KERNEL STARTED!\n");
    serial_writestring("Kabbalistic OS is alive!\n");
    
    while(1) {
        __asm__ volatile("hlt");
    }
}
