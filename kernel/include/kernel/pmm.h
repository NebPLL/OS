#ifndef PMM_H
#define PMM_H

#include <kernel/multiboot.h>
#include <stdint.h>

uint32_t alloc_frame(void);
void free_frame(uint32_t addr);
void init_bitmap(multiboot_info_t *mbi);

#endif
