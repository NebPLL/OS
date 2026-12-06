# OS

A hobby operating system written from scratch for 32-bit x86, booted with GRUB.

This is a learning project: I'm building it to understand how an operating system works, from the lowest level up.

## Current Features

- Text output to the screen
- `printk` function for formatted kernel output
- Global Descriptor Table (GDT)
- Interrupt Descriptor Table (IDT)
- Handlers for the first 32 CPU exceptions
- Keyboard input via hardware interrupt

## Roadmap

- [ ] Memory allocator (custom `malloc`)
- [ ] Paging
- [ ] Shell
- [ ] Framebuffer graphics (instead of VGA text mode)
- [ ] Custom file system (maybe)
- [ ] Custom bootloader (long-term goal, to replace GRUB)

## Building and Running

<!-- Add your build steps here, e.g.: -->
<!--
Requirements: i686-elf cross compiler, NASM, GRUB, QEMU

make
make run
-->

## Resources

- [OSDev Wiki](https://wiki.osdev.org)
