#include "logger.h"

#include "../../drivers/terminal.h"
#include "../../libc/kprintf.h"

static log_level_t current_min_level = LOG_LEVEL_DEBUG;

typedef struct {
  const char *tag;
  uint8_t fg;
} log_style_t;

static const log_style_t styles[] = {
    [LOG_LEVEL_DEBUG] = {"[DEBUG]", VGA_COLOR_DARK_GREY},
    [LOG_LEVEL_INFO] = {"[INFO ]", VGA_COLOR_LIGHT_BLUE},
    [LOG_LEVEL_OK] = {"[ OK  ]", VGA_COLOR_GREEN},
    [LOG_LEVEL_WARN] = {"[WARN ]", VGA_COLOR_YELLOW},
    [LOG_LEVEL_ERROR] = {"[ERROR]", VGA_COLOR_LIGHT_RED},
};

void log_init(void) { current_min_level = LOG_LEVEL_DEBUG; }

void log_set_level(log_level_t min_level) { current_min_level = min_level; }

void klog(log_level_t level, const char *fmt, ...) {
  if (level < current_min_level)
    return;

  const log_style_t *style = &styles[level];

  terminal_set_color(style->fg, VGA_COLOR_BLACK);
  terminal_write(style->tag);
  terminal_putchar(' ');
  terminal_set_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);

  va_list args;
  va_start(args, fmt);
  kvprintf(fmt, args);
  va_end(args);

  terminal_putchar('\n');
}
