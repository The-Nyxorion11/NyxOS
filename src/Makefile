OBJECTS = kernel/bin/loader.o kernel/bin/kmain.o
CC = gcc
CFLAGS = -m32 -nostdlib -ffreestanding -fno-builtin -fno-stack-protector \
         -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c
LDFLAGS = -T kernel/link.ld -melf_i386
AS = nasm
ASFLAGS = -f elf

all: kernel/kernel.elf

kernel/bin/kmain.o: kernel/kmain.c
	mkdir -p kernel/bin
	$(CC) $(CFLAGS) $< -o $@

kernel/bin/loader.o: kernel/loader.s
	mkdir -p kernel/bin
	$(AS) $(ASFLAGS) $< -o $@

kernel/kernel.elf: $(OBJECTS)
	ld $(LDFLAGS) $(OBJECTS) -o $@

nyxos.iso: kernel/kernel.elf
	mkdir -p iso/boot
	cp kernel/kernel.elf iso/boot/kernel.elf
	grub-mkrescue -o $@ iso/

run: nyxos.iso
	qemu-system-i386 -cdrom nyxos.iso
