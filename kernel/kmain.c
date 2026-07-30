#include "../drivers/terminal.h"

#include <stdint.h>

void kernel_main(void) {
  terminal_init();

  const char *text = "excw OS!";
  terminal_write(text);

  while (1) {
    __asm__ volatile("hlt");
  }
}
