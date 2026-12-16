#include <limits.h>
#include <stdint.h>

#include <includes/string_view.h>
#include <includes/hashmap.h>
#include <vendor/unity/unity_internals.h>
#include <vendor/unity/unity.h>

void setUp(void) {}
void tearDown(void) {}

typedef uint8_t errc;

static void test_fails_to_init_if_size_is_not_power_of_two(void)
{
  struct cstdx_hashmap_t map = {0};
  struct cstdx_hash_bucket_t buckets[28] = {0};
  TEST_ASSERT_EQUAL_UINT8(CSTDX_HASHMAP_ERR_INVALID_CAPACITY, cstdx_hash_map_init(&map, buckets, 28));
  TEST_ASSERT_EQUAL_UINT8(CSTDX_HASHMAP_ERR_INVALID_CAPACITY, cstdx_hash_map_init(&map, buckets,  0));
  TEST_ASSERT_EQUAL_UINT8(0, cstdx_hash_map_init(&map, buckets,  16));
}

int main(void)
{
  UNITY_BEGIN();
  RUN_TEST(test_fails_to_init_if_size_is_not_power_of_two);
  return UNITY_END();
}

