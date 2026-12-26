/* Keep .data and .bss off the last 8 KiB page of the executable SPARC PLT. */
SECTIONS { . = ALIGN(0x2000); } INSERT BEFORE .data;
