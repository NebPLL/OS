#ifndef IDT_H
#define IDT_H

#include <stdint.h>

struct registers {
  uint32_t gs, fs, es, ds;
  uint32_t edi, esi, ebp, esp_dummy, ebx, edx, ecx, eax;
  uint32_t int_no, err_code;
  uint32_t eip, cs, eflags;
} __attribute__((packed));

void idt_init(void);

#endif
