# Kernel API Documentation

## Display Functions

### VGA Text Mode

#### `void terminal_initialize(void)`
Initializes the VGA text mode display. Clears screen to black and sets default colors.

**Parameters:** None  
**Returns:** void

**Example:**
```c
terminal_initialize();
```

---

#### `void terminal_setcolor(uint8_t color)`
Sets the color for subsequent text output.

**Parameters:**
- `color`: Color attribute byte (foreground | background << 4)

**Returns:** void

**Example:**
```c
uint8_t cyan_on_black = vga_entry_color(VGA_LIGHT_CYAN, VGA_BLACK);
terminal_setcolor(cyan_on_black);
```

---

#### `void terminal_putchar(char c)`
Outputs a single character to the current cursor position.

**Parameters:**
- `c`: Character to display. Newline (`\n`) moves to next line.

**Returns:** void

**Example:**
```c
terminal_putchar('A');
terminal_putchar('\n');
```

---

#### `void terminal_writestring(const char* data)`
Outputs a null-terminated string to the display.

**Parameters:**
- `data`: Pointer to null-terminated string

**Returns:** void

**Example:**
```c
terminal_writestring("Hello, Kabbalistic OS!\n");
```

---

#### `uint8_t vga_entry_color(enum vga_color fg, enum vga_color bg)`
Creates a color attribute byte from foreground and background colors.

**Parameters:**
- `fg`: Foreground color (see `enum vga_color`)
- `bg`: Background color

**Returns:** Color attribute byte

**Example:**
```c
uint8_t color = vga_entry_color(VGA_YELLOW, VGA_BLUE);
```

---

### Serial Port

#### `void serial_init(void)`
Initializes COM1 serial port for debugging output.

**Parameters:** None  
**Returns:** void

**Configuration:** 38400 baud, 8 data bits, no parity, 1 stop bit (8N1)

**Example:**
```c
serial_init();
```

---

#### `void serial_putchar(char c)`
Outputs a single character to the serial port.

**Parameters:**
- `c`: Character to output

**Returns:** void

**Example:**
```c
serial_putchar('X');
```

---

#### `void serial_writestring(const char* str)`
Outputs a null-terminated string to the serial port.

**Parameters:**
- `str`: Pointer to null-terminated string

**Returns:** void

**Example:**
```c
serial_writestring("Debug: System initialized\n");
```

---

## Utility Functions

#### `size_t strlen(const char* str)`
Calculates the length of a null-terminated string.

**Parameters:**
- `str`: Pointer to null-terminated string

**Returns:** Number of characters (excluding null terminator)

**Example:**
```c
const char* msg = "Hello";
size_t len = strlen(msg);  // Returns 5
```

---

## Color Constants

### `enum vga_color`

Available VGA colors for use with display functions:
```c
VGA_BLACK         = 0
VGA_BLUE          = 1
VGA_GREEN         = 2
VGA_CYAN          = 3
VGA_RED           = 4
VGA_MAGENTA       = 5
VGA_BROWN         = 6
VGA_LIGHT_GREY    = 7
VGA_DARK_GREY     = 8
VGA_LIGHT_BLUE    = 9
VGA_LIGHT_GREEN   = 10
VGA_LIGHT_CYAN    = 11
VGA_LIGHT_RED     = 12
VGA_LIGHT_MAGENTA = 13
VGA_YELLOW        = 14
VGA_WHITE         = 15
```

---

## Memory Constants
```c
#define VGA_MEMORY 0xB8000   // VGA text buffer address
#define VGA_WIDTH 80         // Screen width in characters
#define VGA_HEIGHT 25        // Screen height in characters
#define SERIAL_PORT 0x3F8    // COM1 base address
```

---

## Usage Examples

### Colorful Output
```c
void display_greeting(void) {
    terminal_initialize();
    
    terminal_setcolor(vga_entry_color(VGA_YELLOW, VGA_BLUE));
    terminal_writestring("Welcome to Kabbalistic OS\n");
    
    terminal_setcolor(vga_entry_color(VGA_WHITE, VGA_BLACK));
    terminal_writestring("System ready.\n");
}
```

### Debugging with Serial
```c
void debug_function(int value) {
    serial_writestring("Entering debug_function\n");
    
    // ... function code ...
    
    serial_writestring("Exiting debug_function\n");
}
```

### Multiple Color Sections
```c
void display_status(void) {
    terminal_setcolor(vga_entry_color(VGA_GREEN, VGA_BLACK));
    terminal_writestring("[OK] ");
    
    terminal_setcolor(vga_entry_color(VGA_WHITE, VGA_BLACK));
    terminal_writestring("System check passed\n");
}
```
