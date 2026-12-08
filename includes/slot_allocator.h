#ifndef CSTDX_SLOT_ALLOCATOR
#define CSTDX_SLOT_ALLOCATOR

/*
 * Slotted Arena works the following way:
 * struct cstdx_slotted_arena_t arena = {0};
 * uint8_t err = cstdx_slotted_arena_init(&arena);
 * if (err) { return err; }
 * Now we have a CSTDX_SLOTTED_ARENA_SLOT_COUNT to choose from, whenever e do a cstdx_slotted_arena_alloc(&arena);
 * The allocator returns a block that has CSTDX_SLOTTED_ARENA_SLOT_SIZE.
 * Whenever we are done with this block we can give it back to the allocator through cstdx_slotted_arena_free_slot(&arena, slot_addr);
 * Then this slot can be re-used whenever necessary.

 * The cstdx_slotted_arena_t struct must be owned by 1 and only 1 place, no copies allowed, as it would make the bitmaps diverge and invalidate
 * the bookeping. If running on threaded environments, each thread must either:
 * - Receive a chunk of slots;
 * - Receive its very own arena allocator;
 * But this has to be handled by the caller, the arena API doesn't give any synchronization guarantees;

 * Notes:
 * - supplying underlying buffers is not possible, the allocator, when calling, cstdx_slotted_arena_init allocates through mmap.
 * - slotted arenas must be freed, otherwise the memory chunk will be, forever mapped.
 * - failure can happen in very few ways, they are:
 *   - Failed to mmap: happens when we can't map a file to the process, it is usually a fatal failure, but the user can decide how to handle it.
 *   - Failed to allocate: happens when we can't find a free slot. This means the allocator has ran out of memory, to fix the user must, either free memory or allocate a new arena.
 *   - Failed to ummap: happens when the OS reject the unmapping operation, it is usually a fatal failure, but we return it so the user of the API can decide how to handle it.
*/

#include <stdint.h>

#define CSTDX_SLOTTED_ARENA_SIZE        (256 * 1024)
#define CSTDX_SMALLEST_SLOT_SIZE        (64)
#define CSTDX_SLOTTED_ARENA_BITMAP_SIZE ((CSTDX_SLOTTED_ARENA_SIZE / CSTDX_SMALLEST_SLOT_SIZE) / 8)

#define CSTDX_SLOTTED_ARENA_ERR_FAILED_TO_MMAP    1
#define CSTDX_SLOTTED_ARENA_ERR_FAILED_TO_UNMAP   2
#define CSTDX_SLOTTED_ARENA_ERR_INVALID_SLOT_SIZE 3

struct cstdx_slotted_arena_t {
  uint8_t *base;
  uint8_t occupied_bitmap[CSTDX_SLOTTED_ARENA_BITMAP_SIZE];
  uint32_t ___dangerous_private_field_dont_change_it_slot_size;
};

/*
  * Initializes the arena to be ready to allocate memory from. Each slot is set to the CSTDX_SMALLEST_SLOT_SIZE
  * Calling cstdx_slotted_arena_init on an already initialized arena leaks its base pointer.
  * Always call it on a zero-initialized stack-allocated value.
  * @param struct cstdx_slotted_arena_t *a is the arena that is stack allocated. We initialize the base pointer to point to mapped data.
  * @returns CSTDX_SLOTTED_ARENA_ERR_FAILED_TO_MMAP if fails to mmap the memory, 0 otherwise.
*/
uint8_t cstdx_slotted_arena_init(struct cstdx_slotted_arena_t *a);

/*
  * Initializes the arena to be ready to allocate memory from. Each slot has size slot_size
  * Calling cstdx_slotted_arena_init on an already initialized arena leaks its base pointer.
  * Always call it on a zero-initialized stack-allocated value.
  * @param struct cstdx_slotted_arena_t *a is the arena that is stack allocated. We initialize the base pointer to point to mapped data.
  * @param uint32_t slot_size is the size of each slot, must be a power of 2, larger than CSTDX_SMALLEST_SLOT_SIZE and smaller than CSTDX_SLOTTED_ARENA_SIZE
  * @returns CSTDX_SLOTTED_ARENA_ERR_FAILED_TO_MMAP if fails to mmap the memory, CSTDX_SLOTTED_ARENA_ERR_INVALID_SLOT_SIZE if the size is not valid, 0 otherwise.
*/
uint8_t cstdx_slotted_arena_init_with_slot_size(struct cstdx_slotted_arena_t *a, uint32_t slot_size);

/*
  * Allocates a CSTDX_SLOTTED_ARENA_SLOT_SIZE slot from the arena a;
  * @param struct cstdx_slotted_arena_t *a is the arena that is going to have its chunk removed.
  * @returns NULL if no slot is available, a pointer to the data otherwise.
*/
void *cstdx_slotted_arena_alloc(struct cstdx_slotted_arena_t *a);

/*
  * Gives a slot back to the allocator.
  * @param struct cstdx_slotted_arena_t *a is the arena that is going to have its chunk returned to.
  * @param void *slot is the slot that is now available for further cstdx_slotted_arena_alloc
  * Note: There is no problem with double frees, since we have the bookeeping to figure out whether a slot is free or not.
  * We just noop if the slot is already free.
  * Note: freeing a slot that was not given by the allocator results in out of bounds reads and UB.
*/
void cstdx_slotted_arena_free_slot(struct cstdx_slotted_arena_t *a, void *slot);

/*
  * Unmaps the arena back to the OS.
  * @param struct cstdx_slotted_arena_t *a is the arena that is going to have its base pointer deallocated.
  * @returns CSTDX_SLOTTED_ARENA_ERR_FAILED_TO_UNMAP if the OS rejects the MUNMAP, 0 otherwise.
  * Note: all the references to slots are going to become stale the moment this is called. So it is important no dereference of those slot pointers happen later.
  * This function nulls the base pointer so further cstdx_slotted_arena_alloc calls fail.
*/
uint8_t cstdx_slotted_arena_free(struct cstdx_slotted_arena_t *a);

#endif
