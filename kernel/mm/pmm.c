#include <kernel/pmm.h>
#include <stdbool.h>
#include <stdint.h>

#define FRAME_SIZE 4096
#define BITMAP_ENTRIES 32768
#define TOTAL_FRAMES (BITMAP_ENTRIES * 32)

static uint32_t bitmap[BITMAP_ENTRIES];
static uint32_t smallest_unused_frame = 0;

extern char kernel_start[];
extern char kernel_end[];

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

static bool frame_used(uint32_t frame) {
  uint32_t array_index = frame / 32;
  uint32_t bit = frame % 32;

  return bitmap[array_index] & (1u << bit);
}

uint32_t alloc_frame(void) {
  for (uint32_t i = smallest_unused_frame; i < TOTAL_FRAMES; i++) {
    if (!frame_used(i)) {
      mark_used(i);

      smallest_unused_frame = i + 1;

      return i * FRAME_SIZE;
    }
  }

  return 0;
}

void free_frame(uint32_t addr) {
  if (addr / FRAME_SIZE < smallest_unused_frame) {
    smallest_unused_frame = addr / FRAME_SIZE;
  }
  mark_free(addr / FRAME_SIZE);
}

void init_bitmap(multiboot_info_t *mbi) {
  for (uint32_t i = 0; i < sizeof(bitmap) / sizeof(bitmap[0]); i++) {
    bitmap[i] = 0xFFFFFFFF;
  }

  for (uint32_t i = 0; i < mbi->mmap_length;
       i += sizeof(multiboot_memory_map_t)) {
    multiboot_memory_map_t *mmmt =
        (multiboot_memory_map_t *)(mbi->mmap_addr + i);

    if (mmmt->type == MULTIBOOT_MEMORY_AVAILABLE) {
      uint64_t start = mmmt->addr;
      if (start >= 0x100000000ULL) {
        continue;
      }

      uint64_t end = mmmt->addr + mmmt->len;
      if (end >= 0x100000000ULL) {
        end = 0x100000000ULL;
      }

      uint32_t start_frame = (start + 4095) / FRAME_SIZE;
      uint32_t end_frame = end / FRAME_SIZE;

      for (uint32_t j = start_frame; j < end_frame; j++) {
        mark_free(j);
      }
    }
  }

  // Reserve first MB
  for (uint32_t i = 0; i <= 255; i++) {
    mark_used(i);
  }

  uint32_t kstart = (uint32_t)kernel_start / FRAME_SIZE;
  uint32_t kend = ((uint32_t)kernel_end + FRAME_SIZE - 1) / FRAME_SIZE;

  for (uint32_t f = kstart; f < kend; f++) {
    mark_used(f);
  }
}
