#include "vendor/unity/unity_internals.h"
#include <limits.h>

#include <includes/page_allocator.h>
#include <vendor/unity/unity.h>

void setUp(void) {}
void tearDown(void) {}

static void test_can_allocate_a_page_and_write_into_it(void)
{
  struct cstdx_page_block_t block = {0};
  TEST_ASSERT_EQUAL_UINT8(0, cstdx_page_alloc(&block, 64));
  TEST_ASSERT_NOT_EQUAL_UINT8(0, block.len);
  TEST_ASSERT_NOT_EQUAL(NULL, block.base);

  TEST_ASSERT_EQUAL_UINT8(0, cstdx_page_free(&block));
}
int main(void)
{
  UNITY_BEGIN();
  RUN_TEST(test_can_allocate_a_page_and_write_into_it);
  return UNITY_END();
}
