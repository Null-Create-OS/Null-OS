CC = i686-elf-gcc
CFLAGS = -ffreestanding -O2 -Wall -Wextra
LDFLAGS = -T linker.ld -nostdlib

SRC_DIR = src
SRCS = $(SRC_DIR)/kernel.c \
       $(SRC_DIR)/screen.c \
       $(SRC_DIR)/keyboard.c \
       $(SRC_DIR)/commands.c \
       $(SRC_DIR)/string.c

OBJS = $(SRCS:.c=.o)

all: kernel.bin

kernel.bin: $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $(OBJS)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

run: kernel.bin
	qemu-system-i386 -kernel kernel.bin

clean:
	rm -f $(SRC_DIR)/*.o kernel.bin
