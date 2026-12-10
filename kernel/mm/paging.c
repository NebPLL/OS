#include "kernel/paging.h"
#include "kernel/pmm.h"
#include "kernel/printk.h"
#include <lib/string.h>
#include <stdint.h>

uint32_t *page_table;
uint32_t *page_directory;

void paging_init(void) {
  page_table = (uint32_t *)alloc_page();
  if (page_table == 0) {
    printk("Not enough memory for page_table.\n");
    return;
  }

  for (size_t i = 0; i < 1024; i++) {
    page_table[i] = (i * 4096) | 0x003;
  }

  page_directory = (uint32_t *)alloc_page();
  if (page_directory == 0) {
    printk("Not enough memory for page_directory.\n");
    return;
  }
  memset(page_directory, 0, 4096);

  page_directory[0] = (uint32_t)page_table | 0x3;
  page_directory[1023] = (uint32_t)page_directory | 0x3;

  load_c3(page_directory);
}
