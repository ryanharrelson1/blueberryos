#include "paging.h"
#include "pmm.h"
#include "../lib/lib.h"


static inline uint64_t* get_recursive_l0(void)
{
    return (uint64_t*)RECURSE_L0_VA;
}

static inline uint64_t* recursive_l1(uint64_t i0)
{
    return (uint64_t*)RECURSIVE_L1_VA(i0);
}

static inline uint64_t* recursive_l2(uint64_t i0, uint64_t i1)
{
    return (uint64_t*)RECURSIVE_L2_VA(i0, i1);
}

static inline uint64_t* recursive_l3(uint64_t i0, uint64_t i1, uint64_t i2)
{
    return (uint64_t*)RECURSIVE_L3_VA(i0, i1, i2);
}




uint64_t phys_to_virt(uint64_t phys)
{

    return KERNEL_VIRT_BASE + (phys - KERNEL_PHYS_BASE);
}

uint64_t virt_to_phys(uint64_t virt)
{
    return KERNEL_PHYS_BASE + (virt - KERNEL_VIRT_BASE);
}


static void flush_tlb() {
    asm volatile("dsb ishst; tlbi vmalle1; dsb ish; isb");
}


static inline uint64_t alloc_table_phys(void)
{
    return (uint64_t)pmm_alloc_frame();
} 


int map_page(uint64_t virt, uint64_t phys)
{
    uint64_t i0 = L0_INDEX(virt);
    uint64_t i1 = L1_INDEX(virt);
    uint64_t i2 = L2_INDEX(virt);
    uint64_t i3 = L3_INDEX(virt);

    uint64_t* l0 = get_recursive_l0();

    /*
     * L0 -> L1
     */
    if (!(l0[i0] & PTE_VALID)) {
        uint64_t new_l1_phys = alloc_table_phys();
        if (!new_l1_phys) {
            return -1;
        }

        l0[i0] = (new_l1_phys & PTE_ADDR_MASK) | RECURSIVE_TABLE_FLAGS;

        /*
         * Now that the new table is linked into the hierarchy,
         * reach it through the recursive window and clear it.
         */
        flush_tlb();
        memsets(recursive_l1(i0), 0, PAGE_SIZE);
    }



    uint64_t* l1 = recursive_l1(i0);


    

    /*
     * L1 -> L2
     */
    if (!(l1[i1] & PTE_VALID)) {
                while(1) {}
        uint64_t new_l2_phys = alloc_table_phys();
        if (!new_l2_phys) {
            return -1;
        }
         

        l1[i1] = (new_l2_phys & PTE_ADDR_MASK) | RECURSIVE_TABLE_FLAGS;
        flush_tlb();
        memsets(recursive_l2(i0, i1), 0, PAGE_SIZE);
    }




    uint64_t* l2 = recursive_l2(i0, i1);

    /*
     * L2 -> L3
     */
    if (!(l2[i2] & PTE_VALID)) {
        uint64_t new_l3_phys = alloc_table_phys();
        if (!new_l3_phys) {
            return -1;
        }

        l2[i2] = (new_l3_phys & PTE_ADDR_MASK) | RECURSIVE_TABLE_FLAGS;

        flush_tlb();
        memsets(recursive_l3(i0, i1, i2), 0, PAGE_SIZE);
    }

    uint64_t* l3 = recursive_l3(i0, i1, i2);

    /*
     * Final leaf page mapping
     */
    l3[i3] = (phys & PTE_ADDR_MASK) | KERNEL_PAGE_FLAGS;

    flush_tlb();
    return 0;
}