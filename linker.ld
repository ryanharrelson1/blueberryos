ENTRY(_start)

PHDRS{
    boot PT_LOAD FLAGS(5);
    text PT_LOAD FLAGS(5);
    data PT_LOAD FLAGS(6);
}

SECTIONS{
    . = 0x40080000;


    .boot ALIGN(4K) : AT(ADDR(.boot)){
        KEEP(*(.boot.text))
        KEEP(*(.boot.data))
    } :boot


    . = 0xFFFF000040080000;

    __text_lma_start = 0x40100000;

    .text ALIGN(4K):AT(__text_lma_start){
        *(.text*)
        __text_lma_end = LOADADDR(.text) + SIZEOF(.text);
    } :text

    __rodata_lma_start = (__text_lma_end + 0xFFF)& ~0xFFF;

    .rodata ALIGN(4K):AT(__rodata_lma_start){
        *(.rodata*)
        __rodata_lma_end = LOADADDR(.rodata) + SIZEOF(.rodata);
    }

        __data_lma_start = (__rodata_lma_end + 0xFFF)& ~0xFFF;

    .data ALIGN(4K):AT(__data_lma_start){
        *(.data*)
        __data_lma_end = LOADADDR(.data) + SIZEOF(.data);
    } :data

        __bss_lma_start = (__data_lma_end + 0xFFF)& ~0xFFF;

    .bss ALIGN(4K):AT(__bss_lma_start){
        *(.bss*)
        *(COMMON)
    }

    _kernel_end = .;
    _kernel_phys_end = LOADADDR(.bss) + SIZEOF(.bss);

}