/* STM32F103C8T6 Linker Script */
/* Flash = 64KB, RAM = 20KB */

MEMORY
{
    FLASH (rx) : ORIGIN = 0x08000000, LENGTH = 64K
    RAM   (rwx): ORIGIN = 0x20000000, LENGTH = 20K
}

ENTRY(Reset_Handler)

SECTIONS
{
    /* 程序代码和常量放在 FLASH */
    .text :
    {
        KEEP(*(.isr_vector))     /* 中断向量表 */
        *(.text*)                /* 代码段 */
        *(.rodata*)              /* 只读数据 */
        KEEP(*(.init))
        KEEP(*(.fini))
        _sidata = .;
    } > FLASH

    /* 初始化数据段（从 FLASH 拷贝到 RAM） */
    .data : AT(ADDR(.text) + SIZEOF(.text))
    {
        _sdata = .;
        *(.data*)
        _edata = .;
    } > RAM

    /* 未初始化数据段（BSS） */
    .bss :
    {
        _sbss = .;
        *(.bss*)
        *(COMMON)
        _ebss = .;
    } > RAM

    /* 堆和栈 */
    ._user_heap_stack :
    {
        . = ALIGN(8);
        _end = .;
        PROVIDE(end = .);

        /* 预留堆空间（可根据需要调整） */
        . = . + 2K;
        _heap_end = .;

        /* 栈顶（RAM 末尾） */
        _estack = ORIGIN(RAM) + LENGTH(RAM);
    } > RAM
}
