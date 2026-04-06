all: kernel.elf

kernel.o: kernel/kernel.c
	aarch64-none-elf-gcc -c kernel/kernel.c -o kernel.o -ffreestanding -Wall -Wextra

boot.o: boot.s
	aarch64-none-elf-gcc -c boot.s -o boot.o -ffreestanding -Wall -Wextra

virt_dtb.o: virt.dtb
	aarch64-none-elf-ld -r -b binary virt.dtb -o virt_dtb.o

kernel.elf: boot.o kernel.o virt_dtb.o
	aarch64-none-elf-ld -T linker.ld -o kernel.elf boot.o kernel.o virt_dtb.o

run: kernel.elf
	qemu-system-aarch64 -M virt -cpu cortex-a72 -d guest_errors -m 8G -dtb virt.dtb -kernel kernel.elf

clean:
	rm -f *.o kernel.elf

.PHONY: all clean run
