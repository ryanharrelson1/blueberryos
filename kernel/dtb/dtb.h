#ifndef DTB_H
#define DTB_H
#include <stdint.h>
#include <stddef.h>

#define FDT_MAGIC       0xD00DFEED


#define FDT_BEGIN_NODE 0x00000001
#define FDT_END_NODE 0x00000002
#define FDT_PROP 0x00000003
#define FDT_NOP 0x00000004
#define FDT_END 0x00000009


typedef struct {
    uint32_t magic;
    uint32_t totalsize;
    uint32_t off_dt_struct;
    uint32_t off_dt_strings;
    uint32_t off_mem_rsvmap;
    uint32_t version;
    uint32_t last_comp_version;
    uint32_t boot_cpuid_phys;
    uint32_t size_dt_strings;
    uint32_t size_dt_struct;
} fdt_header_t;

typedef struct {
    uint32_t len;
    uint32_t nameoff;
} fdt_property_t;


typedef struct {
    uint64_t base;
    uint64_t size;
    int valid;
} dtb_mem_info_t;



int dtb_parse_memory(const void* dtb, dtb_mem_info_t* out);

#endif /* DTB_H */