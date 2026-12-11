#include "vendor/unity/unity_internals.h"
#include <limits.h>

#include <includes/page_allocator.h>
#include <vendor/unity/unity.h>

void setUp(void) {}
void tearDown(void) {}

static uint8_t is_power_of_two(size_t s)
{
  return s != 0 && (s & (s - 1)) == 0;
}

static void test_can_allocate_a_page_and_write_into_it(void)
{
  struct cstdx_page_block_t block = {0};
  TEST_ASSERT_EQUAL_UINT8(0, cstdx_page_alloc(&block, 64));
  TEST_ASSERT_NOT_EQUAL_UINT8(0, block.len);
  TEST_ASSERT_NOT_EQUAL(NULL, block.base);

  TEST_ASSERT_TRUE(is_power_of_two(block.len));
  TEST_ASSERT_EQUAL_UINT8(0, cstdx_page_free(&block));
}

static void test_allocates_powers_of_two(void)
{
  struct cstdx_page_block_t block = {0};
  TEST_ASSERT_EQUAL_UINT8(0, cstdx_page_alloc(&block, 65));
  TEST_ASSERT_NOT_EQUAL_UINT8(0, block.len);
  TEST_ASSERT_NOT_EQUAL(NULL, block.base);

  TEST_ASSERT_TRUE(is_power_of_two(block.len));
  TEST_ASSERT_EQUAL(128, block.len);
  TEST_ASSERT_EQUAL_UINT8(0, cstdx_page_free(&block));
}

static void test_can_write_to_addresses_in_the_allocated_range(void)
{
  struct cstdx_page_block_t block = {0};
  TEST_ASSERT_EQUAL_UINT8(0, cstdx_page_alloc(&block, 65));
  TEST_ASSERT_NOT_EQUAL_UINT8(0, block.len);
  TEST_ASSERT_NOT_EQUAL(NULL, block.base);

  uint8_t *bytes = block.base;
  for (size_t i = 0; i < block.len; i++)
  {
    bytes[i] = 0x00;
  }
  uint8_t b[128] = {0x0};
  TEST_ASSERT_EQUAL_MEMORY(b, bytes, block.len);
  TEST_ASSERT_EQUAL_UINT8(0, cstdx_page_free(&block));
}

int main(void)
{
  UNITY_BEGIN();
  RUN_TEST(test_can_allocate_a_page_and_write_into_it);
  RUN_TEST(test_allocates_powers_of_two);
  RUN_TEST(test_can_write_to_addresses_in_the_allocated_range);

  return UNITY_END();
}
