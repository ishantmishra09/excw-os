#ifndef ISR_H
#define ISR_H

#include <stdint.h>

struct isr_frame {
  // saved by pusha
  uint32_t edi;
  uint32_t esi;
  uint32_t ebp;
  uint32_t esp;
  uint32_t ebx;
  uint32_t edx;
  uint32_t ecx;
  uint32_t eax;

  // pushed by ISR stub
  uint32_t vector;
  uint32_t error_code;

  // pushed automatically by the CPU
  uint32_t eip;
  uint32_t cs;
  uint32_t eflags;
};

void isr_handler(struct isr_frame *frame);

#endif
