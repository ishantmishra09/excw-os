#ifndef IDT_H
#define IDT_H

#include <stdint.h>

struct __attribute__((packed)) idt_entry {
  uint16_t offset_low;
  uint16_t selector;
  uint8_t zero;
  uint8_t flags;
  uint16_t offset_high;
};

struct __attribute__((packed)) idt_ptr {
  uint16_t limit;
  uint32_t base;
};

void idt_init(void);

#endif
