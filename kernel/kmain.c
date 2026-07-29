#include <stdint.h>

void kernel_main(void) {
  volatile uint16_t *vga = (volatile uint16_t *)0xB8000;

  const char *text = "excw OS!";
  uint8_t color = 0x0F;

  for (int i = 0; text[i] != '\0'; i++) {
    vga[i] = ((uint16_t)color << 8) | text[i];
  }

  while (1) {
    __asm__ volatile("hlt");
  }
}
