
#include <kernel/printk.h>
#include <kernel/tty.h>
#include <stdarg.h>
#include <stdint.h>

static void put_string(const char *data) {
  terminal_writestring(data ? data : "(null)");
}

static void put_uint(unsigned int data) {

  unsigned int div = 1;
  while (data / div >= 10)
    div *= 10;

  while (div > 0) {
    terminal_putchar('0' + (data / div) % 10);
    div /= 10;
  }
}

static void put_int(int data) {

  unsigned int n;

  if (data < 0) {
    terminal_putchar('-');
    n = 0u - (unsigned int)data;
  } else {
    n = (unsigned int)data;
  }

  put_uint(n);
}

static void put_hex(unsigned int data, const char *hex) {
  unsigned int div = 1;
  while (data / div >= 16)
    div *= 16;

  while (div > 0) {
    terminal_putchar(hex[(data / div) % 16]);
    div /= 16;
  }
}

static void put_pointer(void *data) {
  const char *hex = "0123456789ABCDEF";
  uintptr_t p = (uintptr_t)data;
  int digits = sizeof(uintptr_t) * 2;

  for (int i = digits - 1; i >= 0; i--) {
    unsigned int nibble = (p >> (i * 4)) & 0xF;
    terminal_putchar(hex[nibble]);
  }
}

void printk(const char *data, ...) {
  va_list args;
  va_start(args, data);

  while (*data) {
    if (*data != '%') {
      terminal_putchar(*data);
      data++;
      continue;
    }

    if (*(++data) == 0) {
      break;
    }
    char code = *data;
    data++;

    switch (code) {
    case '%':
      terminal_putchar('%');

      break;
    case 's':
      put_string(va_arg(args, const char *));
      break;
    case 'c':
      terminal_putchar((char)va_arg(args, int));

      break;

    case 'u':

      put_uint(va_arg(args, unsigned int));
      break;
    case 'd':
    case 'i':
      put_int(va_arg(args, int));
      break;

    case 'x':
      put_hex(va_arg(args, unsigned int), "0123456789abcdef");
      break;

    case 'X':
      put_hex(va_arg(args, unsigned int), "0123456789ABCDEF");
      break;

    case 'p':
      terminal_writestring("0x");
      put_pointer(va_arg(args, void *));
      break;

    default:
      terminal_putchar('%');
      terminal_putchar(code);
    }
  }
  va_end(args);
}
