#include "idt.h"

#include "../arch/x86.h"

extern void idt_load(uint32_t);
extern void isr0(void);

static struct idt_entry idt[256];
static struct idt_ptr idtp;

static void idt_set_gate(uint8_t num, uint32_t base, uint16_t selector,
                         uint8_t flags) {
  idt[num].offset_low = base & 0xFFFF;
  idt[num].selector = selector;
  idt[num].zero = 0;
  idt[num].flags = flags;
  idt[num].offset_high = (base >> 16) & 0xFFFF;
}

void idt_init(void) {
  idtp.limit = sizeof(idt) - 1;
  idtp.base = (uint32_t)&idt;

  // CLear Table
  for (int i = 0; i < 256; i++) {
    idt_set_gate(i, 0, 0, 0);
  }

  // Divide by zero exception
  idt_set_gate(0, (uint32_t)isr0, GDT_KERNEL_CODE_SELECTOR,
               IDT_FLAG_INTERRUPT_GATE);

  idt_load((uint32_t)&idtp);
}
