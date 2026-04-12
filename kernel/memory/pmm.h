#ifndef PMM_H
#define PMM_H
#include <stdint.h>
#include <stddef.h>




#define FRAME_SIZE 4096
#define KERNEL_VIRT_BASE 0xFFFF000040080000ULL
#define KERNEL_PHYS_BASE 0x40100000ULL

void pmm_init(uint64_t mem_base, uint64_t mem_size);

uintptr_t pmm_alloc_frame();
void pmm_free_frame(uintptr_t frame);


#endif /* PMM_H */