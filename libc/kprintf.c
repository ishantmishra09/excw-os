#include "kprintf.h"

#include "../drivers/terminal.h"
#include "string.h"

#include <stdarg.h>

void kprintf(const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);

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
    default:
      terminal_putchar('%');
      terminal_putchar(*fmt);
    }

    fmt++;
  }

  va_end(args);
}
