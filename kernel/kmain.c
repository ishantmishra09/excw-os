#include "../drivers/terminal.h"

#include "../libc/kprintf.h"

#include "gdt/gdt.h"
#include "idt/idt.h"
#include "log/logger.h"

#include <stdint.h>

void kernel_main(void) {
  terminal_init();
  log_init();

  kprintf("\t\texcw OS!\n\n");
  log_ok("Kernel Loaded");

  // GDT -------------------------------------------------------------
  log_info("Initializing GDT...");
  gdt_init();
  log_ok("GDT Loaded");

  // IDT -------------------------------------------------------------
  log_info("Initializing IDT...");
  idt_init();
  log_ok("IDT Loaded");

  __asm__ volatile("mov $1, %%eax\n"
                   "xor %%edx, %%edx\n"
                   "xor %%ecx, %%ecx\n"
                   "div %%ecx"
                   :
                   :
                   : "eax", "ecx", "edx");

  while (1) {
    __asm__ volatile("hlt");
  }
}
