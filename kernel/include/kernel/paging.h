#ifndef PAGING_H
#define PAGING_H
#include <stdint.h>

extern void load_c3(uint32_t *page_directory);

extern uint32_t *page_table;
extern uint32_t *page_directory;

void paging_init(void);

#endif
