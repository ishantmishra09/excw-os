#ifndef X86_H
#define X86_H

// GDT Selectors

#define GDT_NULL_SELECTOR 0x00
#define GDT_KERNEL_CODE_SELECTOR 0x08
#define GDT_KERNEL_DATA_SELECTOR 0x10

// GDT Access Bytes

#define GDT_ACCESS_NULL 0x00
#define GDT_ACCESS_KERNEL_CODE 0x9A
#define GDT_ACCESS_KERNEL_DATA 0x92

// GDT Granularity

#define GDT_GRANULARITY 0xCF

#endif
