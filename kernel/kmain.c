#include "../drivers/terminal.h"

#include "../libc/kprintf.h"

#include "gdt/gdt.h"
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

  while (1) {
    __asm__ volatile("hlt");
  }
}
