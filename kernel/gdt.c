#include <kernel/gdt.h>
#include <stdint.h>

struct gdt_entry {
  uint16_t limit_low;
  uint16_t base_low;
  uint8_t base_mid;
  uint8_t access;
  uint8_t granularity;
  uint8_t base_high;
} __attribute__((packed));

struct gdt_ptr {
  uint16_t limit;

  uint32_t base;
} __attribute__((packed));

static struct gdt_entry gdt[5];
static struct gdt_ptr gdt_ptr;

extern void gdt_flush(struct gdt_ptr *p);

static void gdt_set_entry(int index, uint32_t base, uint32_t limit,
                          uint8_t access, uint8_t flags) {
  uint16_t base_low = base & 0xFFFF;
  uint8_t base_mid = (base >> 16) & 0xFF;
  uint8_t base_high = (base >> 24) & 0xFF;

  uint16_t limit_low = limit & 0xFFFF;
  uint8_t granularity = (flags << 4) | ((limit >> 16) & 0xF);

  gdt[index] = (struct gdt_entry){limit_low, base_low,    base_mid,
                                  access,    granularity, base_high};
}

void gdt_init(void) {

  gdt_set_entry(0, 0, 0, 0, 0);

  gdt_set_entry(1, 0, 0xFFFFF, 0x9A, 0xC);
  gdt_set_entry(2, 0, 0xFFFFF, 0x92, 0xC);
  gdt_set_entry(3, 0, 0xFFFFF, 0xFA, 0xC);
  gdt_set_entry(4, 0, 0xFFFFF, 0xF2, 0xC);

  gdt_ptr = (struct gdt_ptr){.limit = sizeof(gdt) - 1, .base = (uint32_t)&gdt};

  gdt_flush(&gdt_ptr);
}
