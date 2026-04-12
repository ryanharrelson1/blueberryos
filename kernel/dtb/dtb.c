#include "dtb.h"


static uint32_t be32_to_cpu(uint32_t x)
{
    return ((x & 0x000000FFU) << 24) |
           ((x & 0x0000FF00U) << 8)  |
           ((x & 0x00FF0000U) >> 8)  |
           ((x & 0xFF000000U) >> 24);
}// This function converts a 32-bit big-endian value to the host's native endianness.



static uint64_t read_cells(const uint32_t* cells, uint32_t count)
{
    uint64_t value = 0;

    for (uint32_t i = 0; i < count; i++) {
        value = (value << 32) | be32_to_cpu(cells[i]);
    }

    return value;
}


static uintptr_t align4(uintptr_t value)
{
    return (value + 3) & ~(uintptr_t)3;
}


static int str_eq(const char* a, const char* b)
{
    while (*a && *b) {
        if (*a != *b) return 0;
        a++;
        b++;
    }

    return (*a == 0 && *b == 0);
}


static int str_starts_with(const char* s, const char* prefix)
{
    while (*prefix) {
        if (*s != *prefix) return 0;
        s++;
        prefix++;
    }
    return 1;
}

static size_t str_len(const char* s)
{
    size_t n = 0;
    while (s[n]) n++;
    return n;
}


int dtb_parse_memory(const void* dtb, dtb_mem_info_t* out)
{
    if (!dtb || !out) return -1;

    const fdt_header_t* hdr = (const fdt_header_t*)dtb;

    if (be32_to_cpu(hdr->magic) != FDT_MAGIC) {
        return -1;
    }

    const uint8_t* struct_block =
        (const uint8_t*)dtb + be32_to_cpu(hdr->off_dt_struct);

    const char* strings_block =
        (const char*)dtb + be32_to_cpu(hdr->off_dt_strings);

    const uint8_t* struct_end =
        struct_block + be32_to_cpu(hdr->size_dt_struct);

    const uint8_t* cur = struct_block;

    const char* current_node = 0;
    int in_memory_node = 0;

    uint32_t address_cells = 2;
    uint32_t size_cells = 2;

    out->base = 0;
    out->size = 0;
    out->valid = 0;

    while (cur < struct_end) {
        uint32_t token = be32_to_cpu(*(const uint32_t*)cur);
        cur += 4;

        switch (token) {
        case FDT_BEGIN_NODE: {
            const char* name = (const char*)cur;
            current_node = name;
            in_memory_node = str_starts_with(name, "memory@");

            cur = (const uint8_t*)align4((uintptr_t)(cur + str_len(name) + 1));
            break;
        }

        case FDT_END_NODE:
            current_node = 0;
            in_memory_node = 0;
            break;

        case FDT_PROP: {
            const fdt_property_t* prop = (const fdt_property_t*)cur;
            uint32_t len = be32_to_cpu(prop->len);
            uint32_t nameoff = be32_to_cpu(prop->nameoff);
            const char* prop_name = strings_block + nameoff;

            cur += sizeof(fdt_property_t);
            const void* value = cur;

            if (current_node && str_eq(current_node, "")) {
                if (str_eq(prop_name, "#address-cells") && len >= 4) {
                    address_cells = be32_to_cpu(*(const uint32_t*)value);
                } else if (str_eq(prop_name, "#size-cells") && len >= 4) {
                    size_cells = be32_to_cpu(*(const uint32_t*)value);
                }
            }

            if (in_memory_node && str_eq(prop_name, "reg")) {
                const uint32_t* cells = (const uint32_t*)value;
                uint32_t needed_len = (address_cells + size_cells) * 4;

                if (len < needed_len) {
                    return -1;
                }

                out->base = read_cells(cells, address_cells);
                out->size = read_cells(cells + address_cells, size_cells);
                out->valid = 1;

                return 0;
            }

            cur = (const uint8_t*)align4((uintptr_t)(cur + len));
            break;
        }

        case FDT_NOP:
            break;

        case FDT_END:
            return out->valid ? 0 : -1;

        default:
            return -1;
        }
    }

    return -1;
}
