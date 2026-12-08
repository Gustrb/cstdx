#include <limits.h>
#include <stdint.h>

#include <includes/slot_allocator.h>
#include <vendor/unity/unity_internals.h>
#include <vendor/unity/unity.h>

void setUp(void) {}
void tearDown() {}

#define __arena_new(a)                                                                                  \
  do {                                                                                                  \
    uint8_t err = cstdx_slotted_arena_init(&a);                                                         \
    TEST_ASSERT_EQUAL_UINT8(0, err);                                                                    \
    TEST_ASSERT_NOT_EQUAL(a.base, NULL);                                                                \
    TEST_ASSERT_EQUAL(a.___dangerous_private_field_dont_change_it_slot_size, CSTDX_SMALLEST_SLOT_SIZE); \
  } while (0);

#define __arena_new_sized(a, size)                                                                      \
  do {                                                                                                  \
    uint8_t err = cstdx_slotted_arena_init_with_slot_size(&a, size);                                    \
    TEST_ASSERT_EQUAL_UINT8(0, err);                                                                    \
    TEST_ASSERT_NOT_EQUAL(a.base, NULL);                                                                \
    TEST_ASSERT_EQUAL(a.___dangerous_private_field_dont_change_it_slot_size, size);                     \
  } while (0);

#define __arena_free(a)                                                          \
  do {                                                                           \
    uint8_t err = cstdx_slotted_arena_free(&a);                                  \
    TEST_ASSERT_EQUAL_UINT8(0, err);                                             \
    TEST_ASSERT_EQUAL(a.base, NULL);                                             \
    TEST_ASSERT_EQUAL(a.___dangerous_private_field_dont_change_it_slot_size, 0); \
  } while (0);

#define __slot_count(a) (CSTDX_SLOTTED_ARENA_SIZE / a.___dangerous_private_field_dont_change_it_slot_size)

static void test_can_allocate_a_slotted_arena(void)
{
  struct cstdx_slotted_arena_t a = {0};
  __arena_new(a);
  __arena_free(a);
}

static void test_can_allocate_a_sized_arena(void)
{
  struct cstdx_slotted_arena_t a = {0};
  __arena_new_sized(a, 256);

  __arena_free(a);
}

static void test_fails_to_allocate_arenas_with_bad_sizes(void)
{
  struct cstdx_slotted_arena_t a = {0};
  uint8_t err = cstdx_slotted_arena_init_with_slot_size(&a, 0);
  TEST_ASSERT_EQUAL_UINT8(CSTDX_SLOTTED_ARENA_ERR_INVALID_SLOT_SIZE, err);

  err = cstdx_slotted_arena_init_with_slot_size(&a, CSTDX_SLOTTED_ARENA_SIZE + 1);
  TEST_ASSERT_EQUAL_UINT8(CSTDX_SLOTTED_ARENA_ERR_INVALID_SLOT_SIZE, err);

  err = cstdx_slotted_arena_init_with_slot_size(&a, CSTDX_SLOTTED_ARENA_SIZE * 2);
  TEST_ASSERT_EQUAL_UINT8(CSTDX_SLOTTED_ARENA_ERR_INVALID_SLOT_SIZE, err);
}

static void test_can_allocate_arenas_with_all_powers_of_two(void)
{
  for (uint32_t power_of_two = CSTDX_SMALLEST_SLOT_SIZE; power_of_two < CSTDX_SLOTTED_ARENA_SIZE; power_of_two = power_of_two * 2)
  {
    struct cstdx_slotted_arena_t a = {0};
    uint8_t err = cstdx_slotted_arena_init_with_slot_size(&a, power_of_two);
    TEST_ASSERT_EQUAL_UINT8(0, err);

    __arena_free(a);
  }
}

static void test_128_bytes_slots_fill_and_reuse(void)
{
  const uint32_t slot_size = 128;
  const size_t slot_count = CSTDX_SLOTTED_ARENA_SIZE / slot_size;
  struct cstdx_slotted_arena_t a = {0};
  __arena_new_sized(a, slot_size);

  uint8_t *first = cstdx_slotted_arena_alloc(&a);
  TEST_ASSERT_NOT_NULL(first);

  for (size_t i = 1; i < slot_count; ++i)
  {
    void *slot = cstdx_slotted_arena_alloc(&a);
    TEST_ASSERT_EQUAL_PTR(first + i * slot_size, slot);
  }

  TEST_ASSERT_NULL(cstdx_slotted_arena_alloc(&a));

  cstdx_slotted_arena_free_slot(&a, first);
  TEST_ASSERT_EQUAL_PTR(first, cstdx_slotted_arena_alloc(&a));
  TEST_ASSERT_NULL(cstdx_slotted_arena_alloc(&a));

  __arena_free(a);
}

static void test_max_sized_slot_allocates_just_once(void)
{
  struct cstdx_slotted_arena_t a = {0};
  __arena_new_sized(a, CSTDX_SLOTTED_ARENA_SIZE);

  TEST_ASSERT_NOT_NULL(cstdx_slotted_arena_alloc(&a));
  TEST_ASSERT_NULL(cstdx_slotted_arena_alloc(&a));

  __arena_free(a);
}

static void test_can_reallocated_a_freed_arena(void)
{
  struct cstdx_slotted_arena_t a = {0};
  __arena_new(a);
  __arena_free(a);

  __arena_new(a);
  for (size_t i = 0; i < CSTDX_SLOTTED_ARENA_BITMAP_SIZE; ++i)
  {
    TEST_ASSERT_EQUAL_UINT8(0, a.occupied_bitmap[i]);
  }

  __arena_free(a);
}

static void test_can_free_twice_an_arena(void)
{  
  struct cstdx_slotted_arena_t a = {0};
  __arena_new(a);

  __arena_free(a);
  __arena_free(a);
}

static void test_freed_arena_returns_null_on_allocation(void)
{
  struct cstdx_slotted_arena_t a = {0};
  __arena_new(a);
  __arena_free(a);

  void *slot = cstdx_slotted_arena_alloc(&a);
  TEST_ASSERT_EQUAL(slot, NULL);
}

static void test_allocating_twice_gives_different_pointers(void)
{
  struct cstdx_slotted_arena_t a = {0};
  __arena_new(a);

  void *slotA = cstdx_slotted_arena_alloc(&a);
  void *slotB = cstdx_slotted_arena_alloc(&a);

  TEST_ASSERT_NOT_EQUAL(NULL, slotA);
  TEST_ASSERT_NOT_EQUAL(NULL, slotB);
  TEST_ASSERT_NOT_EQUAL(slotA, slotB);

  __arena_free(a);
}

static void test_filling_an_arena_makes_its_alloc_return_null(void)
{
  struct cstdx_slotted_arena_t a = {0};
  __arena_new(a);

  for (size_t i = 0; i < __slot_count(a); ++i)
  {
    void *slot = cstdx_slotted_arena_alloc(&a);
    TEST_ASSERT_NOT_EQUAL(NULL, slot);
  }

  void *slot = cstdx_slotted_arena_alloc(&a);
  TEST_ASSERT_EQUAL(NULL, slot);

  __arena_free(a);
}

static void test_allocation_and_deallocation(void)
{  
  struct cstdx_slotted_arena_t a = {0};
  __arena_new(a);

  void *last_slot;
  for (size_t i = 0; i < __slot_count(a); ++i)
  {
    void *slot = cstdx_slotted_arena_alloc(&a);
    TEST_ASSERT_NOT_EQUAL(NULL, slot);
    last_slot = slot;
  }

  void *slot = cstdx_slotted_arena_alloc(&a);
  TEST_ASSERT_EQUAL(NULL, slot);

  cstdx_slotted_arena_free_slot(&a, last_slot);

  slot = cstdx_slotted_arena_alloc(&a);
  TEST_ASSERT_NOT_EQUAL(NULL, slot);
  TEST_ASSERT_EQUAL(slot, last_slot);

  __arena_free(a);
}

static void test_double_free(void)
{
  struct cstdx_slotted_arena_t a = {0};
  __arena_new(a);

  void *slot = cstdx_slotted_arena_alloc(&a);
  TEST_ASSERT_NOT_EQUAL(NULL, slot);

  cstdx_slotted_arena_free_slot(&a, slot);
  cstdx_slotted_arena_free_slot(&a, slot);

  void *new_slot = cstdx_slotted_arena_alloc(&a);
  TEST_ASSERT_EQUAL(slot, new_slot);
  TEST_ASSERT_NOT_EQUAL(NULL, slot);
  
  __arena_free(a);
}

static void test_reusing_slot_7_preserves_slot_8(void)
{
  struct cstdx_slotted_arena_t a = {0};
  __arena_new(a);

  uint8_t *slots[9];
  for (size_t i = 0; i < 9; ++i)
  {
    slots[i] = cstdx_slotted_arena_alloc(&a);    
    TEST_ASSERT_NOT_NULL(slots[i]);
  }

  slots[7][0] = 0x77;
  slots[8][0] = 0x88;

  cstdx_slotted_arena_free_slot(&a, slots[7]);

  uint8_t *reused = cstdx_slotted_arena_alloc(&a);
  TEST_ASSERT_EQUAL_PTR(slots[7], reused);

  reused[0] = 0xAA;
  TEST_ASSERT_EQUAL_UINT8(0x88, slots[8][0]);

  void *next = cstdx_slotted_arena_alloc(&a);
  TEST_ASSERT_EQUAL_PTR(a.base + 9 * a.___dangerous_private_field_dont_change_it_slot_size, next);

  __arena_free(a);
}

int main(void)
{
  UNITY_BEGIN();
  RUN_TEST(test_can_allocate_a_slotted_arena);
  RUN_TEST(test_can_allocate_a_sized_arena);
  RUN_TEST(test_fails_to_allocate_arenas_with_bad_sizes);
  RUN_TEST(test_can_allocate_arenas_with_all_powers_of_two);
  RUN_TEST(test_can_reallocated_a_freed_arena);
  RUN_TEST(test_can_free_twice_an_arena);
  RUN_TEST(test_freed_arena_returns_null_on_allocation);

  RUN_TEST(test_allocating_twice_gives_different_pointers);
  RUN_TEST(test_filling_an_arena_makes_its_alloc_return_null);

  RUN_TEST(test_allocation_and_deallocation);
  RUN_TEST(test_double_free);

  RUN_TEST(test_reusing_slot_7_preserves_slot_8);
  RUN_TEST(test_128_bytes_slots_fill_and_reuse);
  RUN_TEST(test_max_sized_slot_allocates_just_once);

  return UNITY_END();
}

