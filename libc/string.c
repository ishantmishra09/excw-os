#include "string.h"

size_t strlen(const char *str) {
  size_t len = 0;

  while (str[len])
    len++;

  return len;
}

void reverse(char *str) {
  size_t i = 0;
  size_t j = strlen(str) - 1;

  while (i < j) {
    char t = str[i];
    str[i] = str[j];
    str[j] = t;
    i++;
    j--;
  }
}

void utoa(unsigned int value, char *buffer, int base) {
  const char digits[] = "0123456789ABCDEF";
  int i = 0;

  if (value == 0) {
    buffer[0] = 0;
    buffer[1] = '\0';
    return;
  }

  while (value) {
    buffer[i++] = digits[value % base];
    value /= base;
  }

  buffer[i] = '\0';
  reverse(buffer);
}

void itoa(int value, char *buffer, int base) {

  if (value < 0 && base == 10) {
    *buffer++ = '-';
    unsigned int u = (unsigned int)(-(value + 1)) + 1;
    utoa(u, buffer, base);
    return;
  }

  utoa((unsigned int)value, buffer, base);
}
