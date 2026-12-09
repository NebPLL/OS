#include <kernel/gdt.h>
#include <kernel/idt.h>
#include <kernel/multiboot.h>
#include <kernel/pic.h>
#include <kernel/pmm.h>
#include <kernel/printk.h>
#include <kernel/tty.h>

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Check if the compiler thinks you are targeting the wrong operating system. */
#if defined(__linux__)
#error                                                                         \
    "You are not using a cross-compiler, you will most certainly run into trouble"
#endif

/* This tutorial will only work for the 32-bit ix86 targets. */
#if !defined(__i386__)
#error "This tutorial needs to be compiled with a ix86-elf compiler"
#endif

extern char kernel_start[];
extern char kernel_end[];

void kernel_main(uint32_t magic, multiboot_info_t *mbi) {
  terminal_initialize();

  if (magic != MULTIBOOT_BOOTLOADER_MAGIC) {
    printk("Error: Magic number is not right. Magic Number: 0x%X, Expected: "
           "0x%X\n",
           magic, MULTIBOOT_BOOTLOADER_MAGIC);
    return;
  }

  if (!(mbi->flags >> 6 & 0x1)) {
    printk("Memory map flag not set!\n");
    return;
  }

  gdt_init();
  printk("GDT loaded\n");
  idt_init();
  printk("IDT loaded\n");
  pic_init();
  __asm__ volatile("sti");

  init_bitmap(mbi);

  for (;;)
    __asm__ volatile("hlt");
}
