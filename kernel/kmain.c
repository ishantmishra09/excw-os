#include "../drivers/terminal.h"

#include "../libc/kprintf.h"

#include "gdt/gdt.h"

#include <stdint.h>

void kernel_main(void) {
  terminal_init();

  kprintf("\t\texcw OS!\n\n");

  terminal_set_color(VGA_COLOR_GREEN, VGA_COLOR_BLACK);
  kprintf("[ OK ] ");
  terminal_set_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
  kprintf("Kernel Loaded\n");

  // GDT -------------------------------------------------------------
  kprintf("Initializing GDT...\n");

  gdt_init();

  terminal_set_color(VGA_COLOR_GREEN, VGA_COLOR_BLACK);
  kprintf("[ OK ] ");
  terminal_set_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
  kprintf("GDT Loaded\n");

  while (1) {
    __asm__ volatile("hlt");
  }
}
