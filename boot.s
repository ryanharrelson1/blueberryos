.global _start
.extern _kernel_end
.global ttbr0_l0
.global ttbr1_l0
.section .boot.data, "aw"

.align 8
boot_dtb_ptr:
    .quad 0



.align 16
ttbr0_l0:
    .space 4096
ttbr0_l1:
    .space 4096
ttbr0_l2_ram:
    .space 4096
ttbr1_l0:
    .space 4096
ttbr1_l1:
    .space 4096
ttbr1_l2:
    .space 4096
ttbr1_l3:
    .space 4096

.section .bss

.align 16
boot_stack:
    .space 4096
boot_stack_top:

.section .boot.text, "ax"


_start:
    ldr x0, =boot_stack_top
    mov sp, x0
    bl clear_tables
    bl setup_ttbr0
    bl setup_ttbr1
    bl enable_mmu

    ldr x0, =0xFFFF000040080000
    br x0 
hang: 
    wfe
    b hang


clear_tables:
    ldr x0, =ttbr0_l0
    mov x1, #(4096 * 8) / 8
    mov x2, xzr
1:
    str x2, [x0], #8
    subs x1, x1, #1
    b.ne 1b
    ret


setup_ttbr0:
    ldr x0, =ttbr0_l0
    ldr x1, =ttbr0_l1
    orr x1, x1, #0x003
    str x1, [x0]

    ldr x0, =ttbr0_l1
    ldr x1, =ttbr0_l2_ram
    orr x1, x1, #0x003
    str x1, [x0, #(1 * 8)]

    ldr x0, =ttbr0_l2_ram

    movz x2, #0x0000
    movk x2, #0x4000, lsl #16

    mov x4, #0x701
    orr x3, x2, x4
    str x3, [x0, #(0 * 8)]

    mov x4, #0x200000 
    add x2, x2, x4
    mov x4, #0x701
    orr x3, x2, x4
    str x3, [x0, #(1 * 8)]

    mov x4, #0x200000
    add x2, x2, x4
    mov x4, #0x701
    orr x3, x2, x4
    str x3, [x0, #(2 * 8)]

    mov x4, #0x200000
    add x2, x2, x4
    mov x4, #0x701
    orr x3, x2, x4
    str x3, [x0, #(3 * 8)]

    ret

setup_ttbr1:
    ldr x10, =0xFFFF000040080000

    lsr x11, x10, #39
    and x11, x11, #0x1FF

    lsr x12, x10, #30
    and x12,x12, #0x1FF

    lsr x13, x10, #21
    and x13, x13, #0x1FF

    lsr x14, x10, #12
    and x14, x14, #0x1FF

    ldr x0, =ttbr1_l0
    ldr x1, =ttbr1_l1
    orr x1, x1, #0x003
    str x1, [x0, x11, lsl #3]

    ldr x0, =ttbr1_l0
    ldr x1, =ttbr1_l0
    orr x1, x1, #0x003          // valid + table/page
    orr x1, x1, #(1 << 10)      // AF
    orr x1, x1, #(3 << 8)       // inner shareable
    str x1, [x0, #(511 * 8)]

    ldr x0, =ttbr1_l1
    ldr x1, =ttbr1_l2
    orr x1, x1, #0x003
    str x1, [x0, x12, lsl #3]

    ldr x0, =ttbr1_l2
    ldr x1, =ttbr1_l3
    orr x1, x1, #0x003
    str x1, [x0, x13, lsl #3]

    ldr x20, =0x40100000
    ldr x21, =_kernel_phys_end
    sub x21, x21, x20
    
    ldr x23, =0x400000
    add x21, x21, x23

    add x21, x21, #0xFFF
    lsr x21, x21, #12


    ldr x0, =ttbr1_l3
    mov x22, x14

2:
    cbz x21, 3f
    mov x4, #0x703
    orr x1, x20, x4
    str x1, [x0, x22, lsl #3]
    add x20, x20, #0x1000
    add x22, x22, #1
    subs x21, x21, #1
    b.ne 2b

3:
    ret


enable_mmu:
    movz x0, # 0x04FF
    msr mair_el1, x0

    mov x0, #16
    orr x0, x0, #(16 << 16)
    orr x0, x0, #(1 << 10)
    orr x0, x0, #(2 << 8)
    orr x0, x0, #(3 << 12)
    orr x0, x0, #(1 << 26)
    orr x0, x0, #(2 << 24)
    orr x0, x0, #(3 << 28)
    orr x0, x0, #(2 << 30)
    orr x0, x0, #(2 << 32)
    msr tcr_el1, x0

    ldr x0, = ttbr0_l0
    msr ttbr0_el1, x0

    ldr x0, = ttbr1_l0
    msr ttbr1_el1, x0

    dsb sy
    isb

    mrs x0, sctlr_el1
    orr x0, x0, #(1 << 0)
    orr x0, x0, #(1 << 2)
    orr x0, x0, #(1 << 12)
    msr sctlr_el1, x0
    isb

    ret













