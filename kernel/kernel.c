#include "dtb/dtb.h"
#include "memory/pmm.h"
#include "memory/paging.h"

extern _binary_virt_dtb_start[];
extern _binary_virt_dtb_end[];



void kernel_main(void)
{

    dtb_mem_info_t mem;

    if (dtb_parse_memory(_binary_virt_dtb_start, &mem) != 0) {
        
    }

    pmm_init(mem.base, mem.size);

    uint64_t test_virt = 0xFFFF000040500000ULL;
    uint64_t test_phys = pmm_alloc_frame();

   map_page(test_virt, test_phys);


        while (1) {
            asm volatile("wfe");
        }

    
}




