#include "kernel/paging.h"
#include "kernel/pmm.h"
#include "kernel/printk.h"
#include <lib/string.h>
#include <stdbool.h>
#include <stdint.h>

uint32_t *page_directory;

static uint32_t *page_table;
static uint32_t page_directory_offset;
static uint32_t smallest_page_number;

static uint32_t page_table_addr(uint32_t pd_index) {
  return 0xFFC00000 + pd_index * 0x1000;
}

static void add_pagetable(uint32_t new_page_table) {
  if (page_directory_offset >= 1023) {
    printk("Not enough room in the Page Directory\n");

    return;
  }
  page_directory[page_directory_offset] = new_page_table | 0x3;

  page_directory_offset++;
}

static bool test_page_table(uint32_t index) {
  return page_directory[index] & 0x1;
}

static bool test_page(uint32_t page_nr) {
  uint32_t pd_index = page_nr / 1024;
  uint32_t pt_index = page_nr % 1024;

  if (!test_page_table(pd_index)) {
    return false;
  }

  uint32_t *pt = (uint32_t *)page_table_addr(pd_index);
  return pt[pt_index] & 0x1;
}

void *alloc_page(void) {
  while (smallest_page_number < 1023 * 1024 &&
         test_page(smallest_page_number)) {
    smallest_page_number++;
  }

  if (smallest_page_number >= 1023 * 1024) {
    printk("Error: Ran out of space\n");
    return NULL;
  }

  uint32_t pd_index = smallest_page_number / 1024;
  uint32_t pt_index = smallest_page_number % 1024;

  if (!test_page_table(pd_index)) {
    uint32_t new_page_table = alloc_frame();
    if (new_page_table == 0) {
      printk("Error: Not enough memory for page_table.\n");
      return NULL;
    }

    page_directory_offset = pd_index;
    add_pagetable(new_page_table);

    memset((void *)page_table_addr(pd_index), 0, 4096);
  }

  uint32_t new_page = alloc_frame();
  if (new_page == 0) {
    printk("Error: Not enough memory!\n");
    return NULL;
  }

  uint32_t *_page_table = (uint32_t *)page_table_addr(pd_index);
  _page_table[pt_index] = new_page | 0x3;

  uint32_t smallest_page_number_tmp = smallest_page_number;
  ++smallest_page_number;

  return (void *)(smallest_page_number_tmp * 4096);
}

void free_page(void *addr) {
  uint32_t page_nr = (uint32_t)addr / 4096;

  if (page_nr < 1024 || page_nr >= 1023 * 1024 || !test_page(page_nr)) {
    printk("Error: Invalid page to free\n");
    return;
  }

  uint32_t pd_index = page_nr / 1024;
  uint32_t pt_index = page_nr % 1024;

  uint32_t *pt = (uint32_t *)page_table_addr(pd_index);
  free_frame(pt[pt_index] & 0xFFFFF000);
  pt[pt_index] = 0;

  __asm__ volatile("invlpg (%0)" : : "r"(addr) : "memory");

  if (page_nr < smallest_page_number) {
    smallest_page_number = page_nr;
  }
}

void paging_init(void) {
  page_table = (uint32_t *)alloc_frame();
  if (page_table == 0) {
    printk("Not enough memory for page_table.\n");
    return;
  }

  for (size_t i = 0; i < 1024; i++) {
    page_table[i] = (i * 4096) | 0x003;
  }

  page_directory = (uint32_t *)alloc_frame();
  if (page_directory == 0) {
    printk("Not enough memory for page_directory.\n");
    return;
  }
  memset(page_directory, 0, 4096);

  add_pagetable((uint32_t)page_table);

  page_directory[1023] = (uint32_t)page_directory | 0x3;

  load_c3(page_directory);
}

void page_fault_handler(struct registers *r) {
  uint32_t fault_addr;
  __asm__ volatile("mov %%cr2, %0" : "=r"(fault_addr));

  printk("Fault addr: 0x%x\n", fault_addr);
  printk("Eip: 0x%x\n", r->eip);

  if ((r->err_code & 0x1) == 0) {
    printk("Cause: Page not present\n");
  } else {
    printk("Cause: Protection violation\n");
  }

  if (((r->err_code >> 1) & 0x1) == 0) {
    printk("Access: Read\n");
  } else {
    printk("Access: Write\n");
  }

  if (((r->err_code >> 2) & 0x1) == 0) {
    printk("Mode: Kernel\n");
  } else {
    printk("Mode: User\n");
  }

  if ((r->err_code >> 3) & 0x1) {
    printk("Cause: Reserved bit set in page table entry\n");
  }

  if ((r->err_code >> 4) & 0x1) {
    printk("Access: Instruction fetch\n");
  }

  for (;;)
    __asm__ volatile("cli; hlt");
}
