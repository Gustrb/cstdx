#define _DEFAULT_SOURCE
#include <includes/slot_allocator.h>

#include <stddef.h>
#include <string.h>
#include <sys/mman.h>

uint8_t cstdx_slotted_arena_init(struct cstdx_slotted_arena_t *a)
{
  void *mapping = mmap(NULL, CSTDX_SLOTTED_ARENA_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (mapping == MAP_FAILED)
  {
    return CSTDX_SLOTTED_ARENA_ERR_FAILED_TO_MMAP;
  }

  a->base = mapping;
  memset(a->occupied_bitmap, 0, sizeof a->occupied_bitmap);

  return 0;
}

uint8_t cstdx_slotted_arena_free(struct cstdx_slotted_arena_t *a)
{
  if (a->base == NULL) return 0;

  if (munmap(a->base, CSTDX_SLOTTED_ARENA_SIZE) != 0)
  {
    return CSTDX_SLOTTED_ARENA_ERR_FAILED_TO_UNMAP;
  }

  a->base = NULL;
  return 0;
}

void *cstdx_slotted_arena_alloc(struct cstdx_slotted_arena_t *a)
{
  if (a->base == NULL)
  {
    return NULL;
  }

  for (size_t i = 0; i < CSTDX_SLOTTED_ARENA_SLOT_COUNT; ++i)
  {
    size_t byte = i/8;
    uint8_t mask = (uint8_t)(1u << (i % 8));
    if ((a->occupied_bitmap[byte] & mask) == 0)
    {
      a->occupied_bitmap[byte] |= mask;
      return a->base + i * CSTDX_SLOTTED_ARENA_SLOT_SIZE;
    }
  }

  return NULL;
}

void cstdx_slotted_arena_free_slot(struct cstdx_slotted_arena_t *a, void *slot)
{
  size_t offset = (uint8_t *)slot - a->base;
  size_t i = offset / CSTDX_SLOTTED_ARENA_SLOT_SIZE;
  size_t byte = i / 8;
  uint8_t mask = (uint8_t)(1u << (i % 8));

  a->occupied_bitmap[byte] &= (uint8_t)~mask;
}
