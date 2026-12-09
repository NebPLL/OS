#include <kernel/pmm.h>
#include <stdbool.h>

uint32_t bitmap[32768];
int smallest_unused_frame = 0;

static void mark_used(uint32_t frame) {
  uint32_t array_index = frame / 32;
  uint32_t bit = frame % 32;

  bitmap[array_index] |= 1u << bit;
}

static void mark_free(uint32_t frame) {
  uint32_t array_index = frame / 32;
  uint32_t bit = frame % 32;

  bitmap[array_index] &= ~(1u << bit);
}

static bool frame_unused(uint32_t frame) {
  uint32_t array_index = frame / 32;
  uint32_t bit = frame % 32;

  return bitmap[array_index] & (1u << bit);
}

uint32_t alloc_page(void) {
  for (int i = smallest_unused_frame;
       i < (sizeof(bitmap) / sizeof(bitmap[0])) * 32; i++) {
    if (!frame_unused(i)) {
      mark_used(i);

      smallest_unused_frame = i + 1;

      return i * 4096;
    }
  }

  return 0;
}

void free_page(uint32_t addr) {
  if (addr / 4096 < smallest_unused_frame) {
    smallest_unused_frame = addr / 4096;
  }
  mark_free(addr / 4096);
}

void init_bitmap(multiboot_info_t *mbi) {
  for (uint32_t i = 0; i < sizeof(bitmap) / sizeof(bitmap[0]); i++) {
    bitmap[i] = 0xFFFFFFFF;
  }

  for (int i = 0; i < mbi->mmap_length; i += sizeof(multiboot_memory_map_t)) {
    multiboot_memory_map_t *mmmt =
        (multiboot_memory_map_t *)(mbi->mmap_addr + i);

    if (mmmt->type == MULTIBOOT_MEMORY_AVAILABLE) {
      uint64_t start = mmmt->addr;
      if (start >= 0x100000000) {
        continue;
      }

      uint64_t end = mmmt->addr + mmmt->len;
      if (end >= 0x100000000) {
        end = 0x100000000;
      }

      uint32_t start_frame = (start + 4095) / 4096;
      uint32_t end_frame = end / 4096;

      for (uint32_t j = start_frame; j < end_frame; j++) {
        mark_free(j);
      }
    }
  }

  // Reserve first MB
  for (int i = 0; i <= 255; i++) {
    mark_used(i);
  }
}
