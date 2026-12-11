#include "kernel/paging.h"
#include "kernel/pmm.h"
#include "kernel/printk.h"
#include <lib/string.h>
#include <stdint.h>

uint32_t *page_directory;

static uint32_t *page_table;

static uint32_t page_table_addr(uint32_t pd_index) {
  return 0xFFC00000 + pd_index * 0x1000;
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

bool map_page(uint32_t virt, uint32_t phys, uint32_t flags) {
  uint32_t page_number = virt / 4096;
  uint32_t pd_index = page_number / 1024;
  uint32_t pt_index = page_number % 1024;

  uint32_t *page_table = (uint32_t *)page_table_addr(pd_index);

  if (test_page(page_number)) {
    printk("Error: Page already mapped.\n");
    return false;
  }

  if (!test_page_table(pd_index)) {
    uint32_t new_page_table = alloc_frame();
    if (new_page_table == 0) {
      printk("Error: Not enough memory for page_table.\n");
      return false;
    }

    page_directory[pd_index] =
        new_page_table | PAGE_PRESENT | PAGE_RW | (flags & PAGE_USER);

    __asm__ volatile("invlpg (%0)" : : "r"(page_table) : "memory");

    memset((void *)page_table, 0, 4096);
  }

  page_table[pt_index] = phys | flags | PAGE_PRESENT;

  __asm__ volatile("invlpg (%0)" : : "r"(virt) : "memory");

  return true;
}

uint32_t unmap_page(uint32_t virt) {
  uint32_t page_number = virt / 4096;
  uint32_t pd_index = page_number / 1024;
  uint32_t pt_index = page_number % 1024;

  if (page_number < 1024 || page_number >= 1023 * 1024 ||
      !test_page(page_number)) {
    printk("Error: Invalid page to free\n");
    return 0;
  }

  uint32_t *pt = (uint32_t *)page_table_addr(pd_index);
  uint32_t phys = pt[pt_index] & 0xFFFFF000;
  pt[pt_index] = 0;

  __asm__ volatile("invlpg (%0)" : : "r"(virt) : "memory");

  return phys;
}

uint32_t virt_to_phys(uint32_t virt) {
  uint32_t page_number = virt / 4096;
  uint32_t pd_index = page_number / 1024;
  uint32_t pt_index = page_number % 1024;

  if (page_number >= 1023 * 1024 || !test_page(page_number)) {
    return 0;
  }

  uint32_t *pt = (uint32_t *)page_table_addr(pd_index);
  uint32_t phys = pt[pt_index] & 0xFFFFF000;

  return phys + (virt & 0xFFF);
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

  page_directory[0] = (uint32_t)page_table | PAGE_PRESENT | PAGE_RW;

  page_directory[1023] = (uint32_t)page_directory | PAGE_PRESENT | PAGE_RW;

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
