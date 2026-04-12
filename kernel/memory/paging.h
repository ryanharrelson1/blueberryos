#ifndef PAGING_H
#define PAGING_H

#include <stdint.h>

#define PAGE_SIZE 4096

#define KERNEL_VIRT_BASE 0xFFFF000040080000ULL
#define KERNEL_PHYS_BASE 0x40100000ULL

#define RECURSE_SLOT 511ULL

#define RECURSE_L0_VA \
    (0xFFFF000000000000ULL | \
    (511ULL << 39) | \
    (511ULL << 30) | \
    (511ULL << 21) | \
    (511ULL << 12))

#define RECURSIVE_L1_VA(i0) \
    (0xFFFF000000000000ULL | \
    (RECURSE_SLOT << 39) | \
    (RECURSE_SLOT << 30) | \
    (RECURSE_SLOT << 21) | \
    ((uint64_t)(i0) << 12))

#define RECURSIVE_L2_VA(i0, i1) \
    (0xFFFF000000000000ULL | \
    (RECURSE_SLOT << 39) | \
    (RECURSE_SLOT << 30) | \
    ((uint64_t)(i0) << 21) | \
    ((uint64_t)(i1) << 12))


#define RECURSIVE_L3_VA(i0, i1, i2) \
    (0xFFFF000000000000ULL | \
    (RECURSE_SLOT << 39) | \
    ((uint64_t)(i0) << 30) | \
    ((uint64_t)(i1) << 21) | \
    ((uint64_t)(i2) << 12))






#define PTE_VALID (1ULL << 0)
#define PTE_TABLE (1ULL << 1)

#define PTE_ATTRIDX_NORMAL (0ULL << 2)
#define PTE_SH_INNER (3ULL << 8)
#define PTE_AF (1ULL << 10)
#define PTE_PAGE  (1ULL << 1)

#define PTE_UXN (1ULL << 54)
#define PTE_PXN (1ULL << 53)

#define TABLE_FLAGS (PTE_VALID | PTE_TABLE)
#define KERNEL_PAGE_FLAGS (PTE_VALID | PTE_PAGE | PTE_ATTRIDX_NORMAL | PTE_SH_INNER | PTE_AF | PTE_PXN | PTE_UXN )
#define RECURSIVE_TABLE_FLAGS (PTE_VALID | PTE_TABLE | PTE_ATTRIDX_NORMAL | PTE_SH_INNER | PTE_AF | PTE_PXN | PTE_UXN)

#define PTE_ADDR_MASK 0x0000FFFFFFFFF000ULL


#define L0_INDEX(va) (((va) >> 39) & 0x1FF)
#define L1_INDEX(va) (((va) >> 30) & 0x1FF)
#define L2_INDEX(va) (((va) >> 21) & 0x1FF)
#define L3_INDEX(va) (((va) >> 12) & 0x1FF)

uint64_t phys_to_virt(uint64_t phys);
uint64_t virt_to_phys(uint64_t virt);

void paging_init();

int map_page(uint64_t virt, uint64_t phys);
void unmap_page(uint64_t virt);

#endif /* PAGING_H */
