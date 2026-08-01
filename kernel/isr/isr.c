#include "isr.h"

#include "../log/logger.h"

void isr_handler(void) {
  log_error("\nCPU EXCEPTION\n");

  while (1)
    __asm__ volatile("cli; hlt");
}
