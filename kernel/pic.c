#include "kernel/printk.h"
#include <kernel/io.h>
#include <kernel/keyboard.h>
#include <stdint.h>

#define PIC1_PORT_A 0x20
#define PIC2_PORT_A 0xA0

#define PIC1_START_INTERRUPT 0x20
#define PIC2_START_INTERRUPT 0x28
#define PIC2_END_INTERRUPT PIC2_START_INTERRUPT + 7

#define PIC_ACK 0x20

void pic_acknowledge(unsigned int interrupt) {
  if (interrupt < PIC1_START_INTERRUPT || interrupt > PIC2_END_INTERRUPT)
    return;

  if (interrupt == 33) {
    scancode();
  }

  if (interrupt >= PIC2_START_INTERRUPT)
    outb(PIC2_PORT_A, PIC_ACK);

  outb(PIC1_PORT_A, PIC_ACK);
}

void pic_init(void) {
  outb(0x20, 0x11);

  outb(0x21, 0x20);
  outb(0x21, 0x04);
  outb(0x21, 0x01);
  outb(0x21, 0xFD);

  outb(0xA0, 0x11);

  outb(0xA1, 0x28);
  outb(0xA1, 0x02);
  outb(0xA1, 0x01);
  outb(0xA1, 0xFF);
}
