all: kernel.elf

kernel.o: kernel/kernel.c
	aarch64-none-elf-gcc -c kernel/kernel.c -o kernel.o -ffreestanding -Wall -Wextra

boot.o: boot.s
	aarch64-none-elf-gcc -c boot.s -o boot.o -ffreestanding -Wall -Wextra

virt_dtb.o: virt.dtb
	aarch64-none-elf-ld -r -b binary virt.dtb -o virt_dtb.o

dtb.o: kernel/dtb/dtb.c kernel/dtb/dtb.h
	aarch64-none-elf-gcc -c kernel/dtb/dtb.c -o dtb.o -ffreestanding -Wall -Wextra

lib.o: kernel/lib/lib.c kernel/lib/lib.h
	aarch64-none-elf-gcc -c kernel/lib/lib.c -o lib.o -ffreestanding -Wall -Wextra

pmm.o: kernel/memory/pmm.c kernel/memory/pmm.h
	aarch64-none-elf-gcc -c kernel/memory/pmm.c -o pmm.o -ffreestanding -Wall -Wextra

paging.o: kernel/memory/paging.c kernel/memory/paging.h
	aarch64-none-elf-gcc -c kernel/memory/paging.c -o paging.o -ffreestanding -Wall -Wextra

	
kernel.elf: boot.o kernel.o virt_dtb.o dtb.o lib.o pmm.o paging.o
	aarch64-none-elf-ld -T linker.ld -o kernel.elf boot.o kernel.o virt_dtb.o dtb.o lib.o pmm.o paging.o

run: kernel.elf
	qemu-system-aarch64 -M virt -cpu cortex-a72 -d guest_errors -m 8G -dtb virt.dtb -kernel kernel.elf

clean:
	rm -f *.o kernel.elf

.PHONY: all clean run
