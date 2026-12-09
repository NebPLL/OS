#ifndef PMM_H
#define PMM_H

#include <kernel/multiboot.h>
#include <stdint.h>

uint32_t alloc_page(void);
void free_page(uint32_t addr);
void init_bitmap(multiboot_info_t *mbi);

#endif
