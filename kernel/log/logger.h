#ifndef LOGGER_H
#define LOGGER_H

#include <stdarg.h>
#include <stdint.h>

typedef enum {
  LOG_LEVEL_DEBUG = 0,
  LOG_LEVEL_INFO,
  LOG_LEVEL_OK,
  LOG_LEVEL_WARN,
  LOG_LEVEL_ERROR
} log_level_t;

void log_init(void);

void log_set_level(log_level_t min_level);

void klog(log_level_t level, const char *fmt, ...);

#define log_debug(fmt, ...) klog(LOG_LEVEL_DEBUG, fmt, ##__VA_ARGS__)
#define log_info(fmt, ...) klog(LOG_LEVEL_INFO, fmt, ##__VA_ARGS__)
#define log_ok(fmt, ...) klog(LOG_LEVEL_OK, fmt, ##__VA_ARGS__)
#define log_warn(fmt, ...) klog(LOG_LEVEL_WARN, fmt, ##__VA_ARGS__)
#define log_error(fmt, ...) klog(LOG_LEVEL_ERROR, fmt, ##__VA_ARGS__)

#endif
