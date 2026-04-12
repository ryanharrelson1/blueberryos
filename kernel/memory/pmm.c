#include "pmm.h"
#include "../lib/lib.h"


extern char _kernel_end[]; // Defined in the linker script


static uint8_t* bitmap = 0;
static size_t bitmap_size = 0;
static size_t total_frames = 0;
static uint64_t mem_base = 0;
static uint64_t mem_end = 0;


uintptr_t bitmap_phys_start = 0;
uintptr_t bitmap_phys_end = 0;


static void set_frame(size_t frame) {
    bitmap[frame / 8] |= (1 << (frame % 8));
}


static void clear_frame(size_t frame) {
    bitmap[frame / 8] &= ~(1 << (frame % 8));
}

static int test_frame(size_t frame) {
    return (bitmap[frame / 8] & (1 << (frame % 8))) != 0;
}

static uint64_t align_up(uint64_t value, uint64_t alignment) {
    return (value + alignment - 1) & ~(alignment - 1);
}

static uint64_t virt_to_phys(uint64_t virt)
{
    return KERNEL_PHYS_BASE + (virt - KERNEL_VIRT_BASE);
}

void pmm_init(uint64_t base, uint64_t size) {

    mem_base = base;
    mem_end = base + size;

    total_frames = size / FRAME_SIZE;

    bitmap_size = (total_frames + 7) / 8;
    bitmap_size = align_up(bitmap_size, FRAME_SIZE);

    uint64_t kernel_end_addr = align_up(virt_to_phys((uint64_t)_kernel_end), FRAME_SIZE);


    bitmap_phys_start = kernel_end_addr;
    bitmap_phys_end = bitmap_phys_start + bitmap_size;

    bitmap = (uint8_t*)(KERNEL_VIRT_BASE + (bitmap_phys_start - KERNEL_PHYS_BASE));


    memsets(bitmap, 0, bitmap_size);


    size_t kernel_frames = (bitmap_phys_start  - mem_base) / FRAME_SIZE;
    for (size_t i = 0; i < kernel_frames; i++) {
        set_frame(i);
    }

    size_t bitmap_start_frame = (bitmap_phys_start - mem_base) / FRAME_SIZE;
    size_t bitmap_frames = bitmap_size / FRAME_SIZE;
    for (size_t i = 0; i < bitmap_frames; i++) {
        set_frame(bitmap_start_frame + i);
    }
  

}



uintptr_t pmm_alloc_frame() {
    for (size_t i = 0; i < total_frames; i++) {
        if (!test_frame(i)) {
            set_frame(i);
            return mem_base + i * FRAME_SIZE;
        }
    }
    return 0; // No free frames
}

void pmm_free_frame(uintptr_t frame) {
    if (frame < mem_base || frame >= mem_end) {
        return; // Invalid frame
    }
    size_t frame_index = (frame - mem_base) / FRAME_SIZE;
    clear_frame(frame_index);
}





