# Werkzeuge
CC      := i686-elf-gcc
AS      := i686-elf-as

# Verzeichnisse und Ausgaben
BUILD   := build
ISODIR  := $(BUILD)/isodir
KERNEL  := $(BUILD)/myos.bin
ISO     := $(BUILD)/myos.iso

# Alle Ordner namens "include" finden (z. B. kernel/include, libc/include)
INC_DIRS := $(patsubst ./%,%,$(shell find . -path ./$(BUILD) -prune -o -type d -name include -print))
INCLUDES := -I. $(addprefix -I,$(INC_DIRS))

# Flags
CFLAGS  := -std=gnu99 -ffreestanding -O2 -Wall -Wextra -MMD -MP $(INCLUDES)
LDFLAGS := -T linker.ld -ffreestanding -O2 -nostdlib
LIBS    := -lgcc

# Alle .s- und .c-Dateien rekursiv finden (build/ wird ausgelassen)
S_SRCS  := $(patsubst ./%,%,$(shell find . -path ./$(BUILD) -prune -o -name '*.s' -print))
C_SRCS  := $(patsubst ./%,%,$(shell find . -path ./$(BUILD) -prune -o -name '*.c' -print))

# Endung bleibt im Objektnamen: gdt.c -> gdt.c.o, gdt.s -> gdt.s.o (keine Kollisionen)
OBJS    := $(S_SRCS:%=$(BUILD)/%.o) $(C_SRCS:%=$(BUILD)/%.o)
DEPS    := $(C_SRCS:%=$(BUILD)/%.d)

.PHONY: all run debug clean info

all: $(ISO)

# Assembler-Dateien
$(BUILD)/%.s.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $< -o $@

# C-Dateien
$(BUILD)/%.c.o: %.c
	@mkdir -p $(dir $@)
	$(CC) -c $< -o $@ $(CFLAGS)

# Kernel linken und Multiboot-Header prüfen
$(KERNEL): $(OBJS) linker.ld
	$(CC) $(LDFLAGS) -o $@ $(OBJS) $(LIBS)
	grub2-file --is-x86-multiboot $@ || (echo "FEHLER: kein gültiger Multiboot-Kernel"; rm -f $@; exit 1)

# ISO mit GRUB bauen
$(ISO): $(KERNEL)
	mkdir -p $(ISODIR)/boot/grub
	cp $(KERNEL) $(ISODIR)/boot/myos.bin
	printf 'menuentry "myos" {\n\tmultiboot /boot/myos.bin\n}\n' > $(ISODIR)/boot/grub/grub.cfg
	grub2-mkrescue -o $@ $(ISODIR)

# In QEMU starten
run: $(ISO)
	qemu-system-i386 -cdrom $(ISO)

# Debug-Start: kein Neustart bei Triple Fault, Interrupts loggen, Monitor im Terminal
debug: $(ISO)
	qemu-system-i386 -cdrom $(ISO) -no-reboot -no-shutdown -d int,cpu_reset -monitor stdio

# Zeigt an, was das Makefile gefunden hat (zum Debuggen)
info:
	@echo "Include-Ordner: $(INC_DIRS)"
	@echo "C-Dateien:      $(C_SRCS)"
	@echo "ASM-Dateien:    $(S_SRCS)"
	@echo "Objekte:        $(OBJS)"

clean:
	rm -rf $(BUILD)

-include $(DEPS)
