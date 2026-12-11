#ifndef PAGING_H
#define PAGING_H
#include <kernel/idt.h>
#include <stdbool.h>
#include <stdint.h>

#define PAGE_PRESENT 0x001
#define PAGE_RW 0x002
#define PAGE_USER 0x004
#define PAGE_PWT 0x008
#define PAGE_PCD 0x010
#define PAGE_GLOBAL 0x100

extern void load_c3(uint32_t *page_directory);

extern uint32_t *page_directory;

void paging_init(void);

bool map_page(uint32_t virt, uint32_t phys, uint32_t flags);
uint32_t unmap_page(uint32_t virt);

uint32_t virt_to_phys(uint32_t virt);

void page_fault_handler(struct registers *r);

#endif
