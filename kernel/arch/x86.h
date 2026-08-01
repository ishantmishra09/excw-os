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

// IDT Flags

#define IDT_PRESENT 0x80

#define IDT_RING0 0x00

#define IDT_INTERRUPT_GATE 0x0E
#define IDT_TRAP_GATE 0x0F

#define IDT_FLAG_INTERRUPT_GATE                                                \
  (IDT_PRESENT | IDT_RING0 | IDT_INTERRUPT_GATE) // 0x8E

#define IDT_FLAG_TRAP_GATE (IDT_PRESENT | IDT_RING0 | IDT_TRAP_GATE) // 0x8F

#endif
