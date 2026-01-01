# Kernel Documentation

## Overview

The Kabbalistic OS kernel (Keter) is a 32-bit x86 microkernel designed around Kabbalistic principles. It provides the foundational layer upon which all other system components operate.

## Boot Process

### 1. BIOS/UEFI Stage
- Computer powers on
- BIOS/UEFI performs Power-On Self Test (POST)
- BIOS loads GRUB bootloader from the CD/ISO

### 2. GRUB Stage
- GRUB displays boot menu with "Kabbalistic OS" option
- User selects OS (or auto-boots after timeout)
- GRUB loads the multiboot-compliant kernel into memory
- GRUB passes control to kernel entry point

### 3. Kernel Initialization
- Assembly code in `boot.asm` executes first
- Stack is set up at `stack_top`
- Control transfers to `kernel_main()` in C

### 4. Kernel Main
- Serial port initialized for debugging
- VGA text mode initialized (80x25, color text)
- Tree of Life displayed
- Kernel enters idle loop with `hlt` instruction

## Memory Layout
```
0x00000000 - 0x000003FF  Real Mode IVT (not used)
0x00000400 - 0x000004FF  BIOS Data Area
0x00000500 - 0x00007BFF  Free conventional memory
0x00007C00 - 0x00007DFF  Boot sector load area
0x00100000 - ?           Kernel loaded here (1MB mark)
0xB8000    - 0xB8FA0     VGA text mode buffer
```

## Multiboot Specification

The kernel follows the Multiboot specification version 1, allowing it to be loaded by GRUB.

### Multiboot Header (boot.asm)
```nasm
MBOOT_MAGIC     equ 0x1BADB002      ; Magic number
MBOOT_FLAGS     equ 0x00000003       ; Flags (align + meminfo)
MBOOT_CHECKSUM  equ -(MBOOT_MAGIC + MBOOT_FLAGS)
```

The header must be in the first 8KB of the kernel and be 4-byte aligned.

## VGA Text Mode

### Memory-Mapped Display

VGA text mode provides an 80x25 character display at memory address `0xB8000`.

Each character cell is 2 bytes:
- Byte 0: ASCII character code
- Byte 1: Attribute byte (colors)

### Attribute Byte Format
```
Bit:     7  6  5  4  3  2  1  0
        [Blink][Background][Foreground]
```

- Bits 0-3: Foreground color (16 colors)
- Bits 4-6: Background color (8 colors)
- Bit 7: Blink/Bright background

### Color Codes
```c
0 = Black          8 = Dark Grey
1 = Blue           9 = Light Blue
2 = Green         10 = Light Green
3 = Cyan          11 = Light Cyan
4 = Red           12 = Light Red
5 = Magenta       13 = Light Magenta
6 = Brown         14 = Yellow
7 = Light Grey    15 = White
```

## Serial Port Communication

### COM1 Port (0x3F8)

Used for debugging output visible in QEMU's `-nographic` mode.

### Initialization Sequence

1. Disable interrupts: Write 0x00 to PORT+1
2. Enable DLAB: Write 0x80 to PORT+3
3. Set baud rate: Write divisor to PORT and PORT+1
4. Set line protocol: Write 0x03 to PORT+3 (8N1)

### Output

Write characters directly to PORT (0x3F8).

## Key Functions

### `kernel_main()`
Entry point called from assembly. Initializes all systems and displays boot message.

### `terminal_initialize()`
Clears VGA screen and sets default colors.

### `terminal_writestring(const char* str)`
Outputs string to VGA display.

### `serial_writestring(const char* str)`
Outputs string to serial port for debugging.

### `terminal_setcolor(uint8_t color)`
Changes the current text color for subsequent output.

## Current Limitations

- No interrupt handling (runs with `cli` - interrupts disabled)
- No memory management beyond static allocation
- No process/task switching
- No file system
- No keyboard input
- Halts after boot display

## Next Development Steps

1. **Interrupt Descriptor Table (IDT)**: Enable hardware interrupts
2. **Keyboard Driver**: Read PS/2 keyboard input
3. **Command Parser**: Interpret user commands
4. **Memory Manager**: Dynamic allocation (malloc/free)
5. **Scheduler**: Multi-tasking support

## Debugging

### Serial Output
All kernel operations can be debugged via serial port:
```bash
qemu-system-i386 -cdrom os.iso -nographic
```

### Adding Debug Output
```c
serial_writestring("Debug: entered function X\n");
```

### Common Issues

**Kernel doesn't boot:**
- Check multiboot header alignment
- Verify GRUB config path: `/boot/kernel.bin`
- Ensure kernel.bin is multiboot-compliant: `grub-file --is-x86-multiboot kernel.bin`

**VGA output not visible:**
- VGA requires graphical QEMU mode or `-curses`
- Use `-nographic` and serial output for headless environments

**Kernel hangs:**
- Check for infinite loops
- Verify stack is properly set up
- Add serial debug messages to track execution

## References

- [OSDev Wiki](https://wiki.osdev.org/)
- [Multiboot Specification](https://www.gnu.org/software/grub/manual/multiboot/multiboot.html)
- [Intel x86 Manuals](https://www.intel.com/content/www/us/en/developer/articles/technical/intel-sdm.html)
