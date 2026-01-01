ASM=nasm
CC=gcc
LD=ld

ASMFLAGS=-f elf32
CFLAGS=-m32 -ffreestanding -O2 -Wall -Wextra -fno-exceptions -fno-pie -no-pie
LDFLAGS=-m elf_i386 -T linker.ld -nostdlib

BOOT_OBJ=boot/boot.o
KERNEL_OBJ=kernel/kernel.o

all: os.iso

boot/boot.o: boot/boot.asm
	$(ASM) $(ASMFLAGS) boot/boot.asm -o boot/boot.o

kernel/kernel.o: kernel/kernel.c
	$(CC) $(CFLAGS) -c kernel/kernel.c -o kernel/kernel.o

kernel.bin: $(BOOT_OBJ) $(KERNEL_OBJ)
	$(LD) $(LDFLAGS) -o kernel.bin $(BOOT_OBJ) $(KERNEL_OBJ)

os.iso: kernel.bin
	cp kernel.bin iso/boot/kernel.bin
	grub-mkrescue -o os.iso iso

run: os.iso
	qemu-system-i386 -cdrom os.iso -nographic

clean:
	rm -f boot/*.o kernel/*.o kernel.bin os.iso
	rm -rf iso/boot/kernel.bin

.PHONY: all run clean
