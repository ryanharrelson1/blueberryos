typedef unsigned int  u32;
typedef unsigned long u64;
typedef unsigned char u8;

extern u8 _binary_virt_dtb_start[];
extern u8 _binary_virt_dtb_end[];

volatile u32 dtb_magic_raw;
volatile u32 dtb_magic;
volatile u32 dtb_totalsize;
volatile u32 dtb_off_struct;
volatile u32 dtb_off_strings;
volatile u32 dtb_off_mem_rsvmap;
volatile u32 dtb_version;
volatile u32 dtb_last_comp_version;

static u32 be32_to_cpu(u32 x);

void kernel_main(void)
{
    u8* dtb = _binary_virt_dtb_start;
    u32* hdr = (u32*)dtb;

    dtb_magic_raw         = hdr[0];
    dtb_magic             = be32_to_cpu(hdr[0]);
    dtb_totalsize         = be32_to_cpu(hdr[1]);
    dtb_off_struct        = be32_to_cpu(hdr[2]);
    dtb_off_strings       = be32_to_cpu(hdr[3]);
    dtb_off_mem_rsvmap    = be32_to_cpu(hdr[4]);
    dtb_version           = be32_to_cpu(hdr[5]);
    dtb_last_comp_version = be32_to_cpu(hdr[6]);

    asm volatile(
        "mov x19, %0\n"
        "mov x20, %1\n"
        "mov x21, %2\n"
        "mov x22, %3\n"
        "mov x23, %4\n"
        "mov x24, %5\n"
        "mov x25, %6\n"
        "mov x26, %7\n"
        :
        : "r"((u64)dtb_magic_raw),
          "r"((u64)dtb_magic),
          "r"((u64)dtb_totalsize),
          "r"((u64)dtb_off_struct),
          "r"((u64)dtb_off_strings),
          "r"((u64)dtb_off_mem_rsvmap),
          "r"((u64)dtb_version),
          "r"((u64)dtb_last_comp_version)
        : "x19","x20","x21","x22","x23","x24","x25","x26"
    );

    while (1) { }
}

static u32 be32_to_cpu(u32 x)
{
    return ((x & 0x000000FFu) << 24) |
           ((x & 0x0000FF00u) << 8)  |
           ((x & 0x00FF0000u) >> 8)  |
           ((x & 0xFF000000u) >> 24);
}
