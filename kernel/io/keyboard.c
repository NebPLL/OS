#include "kernel/printk.h"
#include <kernel/io.h>
#include <kernel/keyboard.h>
#include <stdbool.h>
#include <stdint.h>

static const unsigned char keymap_normal[128] = {
    [0x02] = '1',          [0x03] = '2',  [0x04] = '3',  [0x05] = '4',
    [0x06] = '5',          [0x07] = '6',  [0x08] = '7',  [0x09] = '8',
    [0x0A] = '9',          [0x0B] = '0',  [0x0C] = '\'', [0x0D] = '^',
    [0x0E] = '\b',         [0x0F] = '\t',

    [0x10] = 'q',          [0x11] = 'w',  [0x12] = 'e',  [0x13] = 'r',
    [0x14] = 't',          [0x15] = 'z',  [0x16] = 'u',  [0x17] = 'i',
    [0x18] = 'o',          [0x19] = 'p',  [0x1A] = 0x81,
    /* ü */ [0x1C] = '\n',

    [0x1E] = 'a',          [0x1F] = 's',  [0x20] = 'd',  [0x21] = 'f',
    [0x22] = 'g',          [0x23] = 'h',  [0x24] = 'j',  [0x25] = 'k',
    [0x26] = 'l',          [0x27] = 0x94,
    /* ö */ [0x28] = 0x84,
    /* ä */ [0x29] = 0x15, /* § */
    [0x2B] = '$',

    [0x56] = '<',          [0x2C] = 'y',  [0x2D] = 'x',  [0x2E] = 'c',
    [0x2F] = 'v',          [0x30] = 'b',  [0x31] = 'n',  [0x32] = 'm',
    [0x33] = ',',          [0x34] = '.',  [0x35] = '-',

    [0x39] = ' ',

    [0x37] = '*',          [0x47] = '7',  [0x48] = '8',  [0x49] = '9',
    [0x4A] = '-',          [0x4B] = '4',  [0x4C] = '5',  [0x4D] = '6',
    [0x4E] = '+',          [0x4F] = '1',  [0x50] = '2',  [0x51] = '3',
    [0x52] = '0',          [0x53] = '.',
};

static const unsigned char keymap_shift[128] = {
    [0x02] = '+',  [0x03] = '"',          [0x04] = '*',
    [0x05] = 0x87, /* ç */
    [0x06] = '%',  [0x07] = '&',          [0x08] = '/',
    [0x09] = '(',  [0x0A] = ')',          [0x0B] = '=',
    [0x0C] = '?',  [0x0D] = '`',          [0x0E] = '\b',
    [0x0F] = '\t',

    [0x10] = 'Q',  [0x11] = 'W',          [0x12] = 'E',
    [0x13] = 'R',  [0x14] = 'T',          [0x15] = 'Z',
    [0x16] = 'U',  [0x17] = 'I',          [0x18] = 'O',
    [0x19] = 'P',  [0x1A] = 0x8A,         /* è */ [0x1B] = '!',
    [0x1C] = '\n',

    [0x1E] = 'A',  [0x1F] = 'S',          [0x20] = 'D',
    [0x21] = 'F',  [0x22] = 'G',          [0x23] = 'H',
    [0x24] = 'J',  [0x25] = 'K',          [0x26] = 'L',
    [0x27] = 0x82, /* é */ [0x28] = 0x85, /* à */ [0x29] = 0xF8, /* ° */
    [0x2B] = 0x9C,                                               /* £ */

    [0x56] = '>',  [0x2C] = 'Y',          [0x2D] = 'X',
    [0x2E] = 'C',  [0x2F] = 'V',          [0x30] = 'B',
    [0x31] = 'N',  [0x32] = 'M',          [0x33] = ';',
    [0x34] = ':',  [0x35] = '_',

    [0x39] = ' ',  [0x37] = '*',
};

static const unsigned char keymap_altgr[128] = {
    [0x03] = '@', [0x04] = '#', [0x08] = '|', [0x0D] = '~',  [0x1A] = '[',
    [0x1B] = ']', [0x28] = '{', [0x2B] = '}', [0x56] = '\\',
};

static bool shift_pressed;
static bool altgr_pressed;
static bool e0;

void scancode(void) {
  uint8_t sc = inb(0x60);

  if (sc == 0xE0) {
    e0 = true;
    return;
  }

  uint8_t kc = sc & 0x7F;
  bool pressed = sc & 0x80;

  if (e0 == true) {
    if (sc == 0x38 || sc == 0xB8) {
      altgr_pressed = !pressed;
    }

    e0 = false;
    return;
  }
  if (kc == 0x2A || kc == 0x36) {
    shift_pressed = !pressed;
    return;
  }

  if (pressed) {
    return;
  }

  if (altgr_pressed) {
    unsigned char c = keymap_altgr[kc];
    if (c == '\0') {
      return;
    }
    printk("%c", c);
    return;
  }

  if (shift_pressed) {
    unsigned char c = keymap_shift[kc];
    if (c == '\0') {
      return;
    }
    printk("%c", c);
    return;
  }

  unsigned char c = keymap_normal[kc];
  if (c == '\0') {
    return;
  }
  printk("%c", c);
}
