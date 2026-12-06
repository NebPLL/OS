#include <kernel/gdt.h>
#include <kernel/idt.h>
#include <kernel/pic.h>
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

void kernel_main(void) {
  terminal_initialize();
  gdt_init();
  printk("GDT loaded\n");
  idt_init();
  printk("IDT loaded\n");
  pic_init();
  __asm__ volatile("sti");

  for (;;)
    __asm__ volatile("hlt");
}
