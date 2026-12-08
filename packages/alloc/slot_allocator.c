#define _DEFAULT_SOURCE
#include <includes/slot_allocator.h>

#include <stddef.h>
#include <string.h>
#include <sys/mman.h>

#define __slot_count(a) (CSTDX_SLOTTED_ARENA_SIZE / a->___dangerous_private_field_dont_change_it_slot_size)

uint8_t cstdx_slotted_arena_init(struct cstdx_slotted_arena_t *a)
{
  return cstdx_slotted_arena_init_with_slot_size(a, CSTDX_SMALLEST_SLOT_SIZE);
}

uint8_t cstdx_slotted_arena_init_with_slot_size(struct cstdx_slotted_arena_t *a, uint32_t slot_size)
{
  if (slot_size < CSTDX_SMALLEST_SLOT_SIZE || slot_size > CSTDX_SLOTTED_ARENA_SIZE || (slot_size & (slot_size-1)) != 0)
  {
    return CSTDX_SLOTTED_ARENA_ERR_INVALID_SLOT_SIZE;
  }

  void *mapping = mmap(NULL, CSTDX_SLOTTED_ARENA_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (mapping == MAP_FAILED)
  {
    return CSTDX_SLOTTED_ARENA_ERR_FAILED_TO_MMAP;
  }

  a->base = mapping;
  memset(a->occupied_bitmap, 0, sizeof a->occupied_bitmap);

  a->___dangerous_private_field_dont_change_it_slot_size = slot_size;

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
  a->___dangerous_private_field_dont_change_it_slot_size = 0;
  return 0;
}

void *cstdx_slotted_arena_alloc(struct cstdx_slotted_arena_t *a)
{
  if (a->base == NULL)
  {
    return NULL;
  }

  for (size_t i = 0; i < __slot_count(a); ++i)
  {
    size_t byte = i/8;
    uint8_t mask = (uint8_t)(1u << (i % 8));
    if ((a->occupied_bitmap[byte] & mask) == 0)
    {
      a->occupied_bitmap[byte] |= mask;
      return a->base + i * a->___dangerous_private_field_dont_change_it_slot_size;
    }
  }

  return NULL;
}

void cstdx_slotted_arena_free_slot(struct cstdx_slotted_arena_t *a, void *slot)
{
  size_t offset = (uint8_t *)slot - a->base;
  size_t i = offset / a->___dangerous_private_field_dont_change_it_slot_size;
  size_t byte = i / 8;
  uint8_t mask = (uint8_t)(1u << (i % 8));

  a->occupied_bitmap[byte] &= (uint8_t)~mask;
}
