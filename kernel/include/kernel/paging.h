#ifndef PAGING_H
#define PAGING_H
#include <kernel/idt.h>
#include <stdint.h>

extern void load_c3(uint32_t *page_directory);

extern uint32_t *page_directory;

void paging_init(void);

void *alloc_page(void);
void free_page(void *addr);

void page_fault_handler(struct registers *r);

#endif
