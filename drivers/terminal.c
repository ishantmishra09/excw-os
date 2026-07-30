#include "terminal.h"

#define VGA_COMMAND_PORT 0x3D4
#define VGA_DATA_PORT 0x3D5

static size_t terminal_row = 0;
static size_t terminal_column = 0;

static uint8_t terminal_color;

static uint16_t *terminal_buffer = (uint16_t *)0xB8000;

// ---------------------------------------------------------------------
static inline void outb(uint16_t port, uint8_t value) {
  __asm__ volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}

// ---------------------------------------------------------------------
static inline uint8_t vga_entry_color(uint8_t fg, uint8_t bg) {
  return fg | (bg << 4);
}

static inline uint16_t vga_entry(unsigned char c, uint8_t color) {
  return (uint16_t)c | ((uint16_t)color << 8);
}

// ---------------------------------------------------------------------
static void terminal_put_entryat(char c, uint8_t color, size_t x, size_t y) {
  terminal_buffer[y * VGA_WIDTH + x] = vga_entry(c, color);
}

// ---------------------------------------------------------------------
static void terminal_update_cursor(void) {
  uint16_t pos = terminal_row * VGA_WIDTH + terminal_column;

  outb(VGA_COMMAND_PORT, 0x0F);
  outb(VGA_DATA_PORT, pos & 0xFF);

  outb(VGA_COMMAND_PORT, 0x0E);
  outb(VGA_DATA_PORT, (pos >> 8) & 0xFF);
}

// ---------------------------------------------------------------------
static void terminal_scroll(void) {
  for (size_t y = 1; y < VGA_HEIGHT; y++) {
    for (size_t x = 0; x < VGA_WIDTH; x++) {
      terminal_buffer[(y - 1) * VGA_WIDTH + x] =
          terminal_buffer[y * VGA_WIDTH + x];
    }
  }

  for (size_t x = 0; x < VGA_WIDTH; x++) {
    terminal_put_entryat(' ', terminal_color, x, VGA_HEIGHT - 1);
  }

  terminal_row = VGA_HEIGHT - 1;
}

// ---------------------------------------------------------------------
// ---------------------------------------------------------------------
void terminal_set_color(uint8_t fg, uint8_t bg) {
  terminal_color = vga_entry_color(fg, bg);
}

// ---------------------------------------------------------------------
void terminal_clear(void) {
  for (size_t y = 0; y < VGA_HEIGHT; y++) {
    for (size_t x = 0; x < VGA_WIDTH; x++) {
      terminal_put_entryat(' ', terminal_color, x, y);
    }
  }

  terminal_row = 0;
  terminal_column = 0;

  terminal_update_cursor();
}

// ---------------------------------------------------------------------
void terminal_init(void) {
  terminal_set_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);

  terminal_clear();
}

// ---------------------------------------------------------------------
void terminal_putchar(char c) {

  switch (c) {

  case '\n':
    terminal_column = 0;
    terminal_row++;
    break;

  case '\r':
    terminal_column = 0;
    break;

  case '\t':
    terminal_column = (terminal_column + 4) & ~(4 - 1);

    if (terminal_column >= VGA_WIDTH) {
      terminal_column = 0;
      terminal_row++;
    }
    break;

  case '\b':
    if (terminal_color > 0) {
      terminal_column--;
      terminal_put_entryat(' ', terminal_color, terminal_column, terminal_row);
    }
    break;

  default:
    terminal_put_entryat(c, terminal_color, terminal_column, terminal_row);

    terminal_column++;

    if (terminal_column >= VGA_WIDTH) {
      terminal_column = 0;
      terminal_row++;
    }
  }

  if (terminal_row >= VGA_HEIGHT) {
    terminal_scroll();
  }

  terminal_update_cursor();
}

// ---------------------------------------------------------------------
void terminal_write(const char *str) {
  while (*str) {
    terminal_putchar(*str++);
  }
}
