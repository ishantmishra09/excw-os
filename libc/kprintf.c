#include "kprintf.h"

#include "../drivers/terminal.h"
#include "string.h"

#include <stdarg.h>

void kvprintf(const char *fmt, va_list args) {
  char buffer[32];

  while (*fmt) {

    if (*fmt != '%') {
      terminal_putchar(*fmt++);
      continue;
    }

    fmt++;

    switch (*fmt) {
    case 'c':
      terminal_putchar((char)va_arg(args, int));
      break;
    case 's':
      terminal_write(va_arg(args, char *));
      break;
    case 'd':
      itoa(va_arg(args, int), buffer, 10);
      terminal_write(buffer);
      break;
    case 'u':
      utoa(va_arg(args, unsigned int), buffer, 10);
      terminal_write(buffer);
      break;
    case 'x':
      utoa(va_arg(args, unsigned int), buffer, 16);
      terminal_write(buffer);
      break;
    case '%':
      terminal_putchar('%');
      break;
    case '\0':
      terminal_putchar('%');
      return;
    default:
      terminal_putchar('%');
      terminal_putchar(*fmt);
    }
    fmt++;
  }
}

void kprintf(const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  kvprintf(fmt, args);
  va_end(args);
}
