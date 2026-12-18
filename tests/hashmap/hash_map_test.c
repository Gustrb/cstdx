#include <limits.h>
#include <stdint.h>

#include <includes/string_view.h>
#include <includes/hashmap.h>
#include <stdio.h>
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

static void test_can_fill_a_hash_map(void)
{
  struct cstdx_hashmap_t map = {0};
  struct cstdx_hash_bucket_t buckets[64] = {0};
  TEST_ASSERT_EQUAL_UINT8(0, cstdx_hash_map_init(&map, buckets,  64));

  char key[65][32];
  for (int i = 0; i < 64; ++i)
  {
    sprintf(key[i], "%d", i);
    cstdx_string_view_t sv = cstdx_string_view_from_cstr(key[i]);

    TEST_ASSERT_EQUAL(CSTDX_HASH_INSERTED, cstdx_hash_map_put(&map, sv, key[i]));
    TEST_ASSERT_EQUAL(CSTDX_HASH_UPDATED, cstdx_hash_map_put(&map, sv, key[i]));
  }

  sprintf(key[64], "%d", 64);
  cstdx_string_view_t sv = cstdx_string_view_from_cstr(key[64]);
  TEST_ASSERT_EQUAL(CSTDX_HASH_FULL, cstdx_hash_map_put(&map, sv, key));

  
  for (int i = 0; i < 64; ++i)
  {
    cstdx_string_view_t sv = cstdx_string_view_from_cstr(key[i]);
    void *out = NULL;

    TEST_ASSERT_EQUAL(1, cstdx_hash_map_get(&map, sv, &out));
    TEST_ASSERT_NOT_NULL(out);
    TEST_ASSERT_EQUAL_PTR(key[i], out);
  }
}

static void test_get_on_an_empty_map_returns_zero(void)
{
  struct cstdx_hashmap_t map = {0};
  struct cstdx_hash_bucket_t buckets[64] = {0};
  TEST_ASSERT_EQUAL_UINT8(0, cstdx_hash_map_init(&map, buckets,  64));
  cstdx_string_view_t sv = cstdx_string_view_from_cstr("hello");
  void *out = NULL;

  TEST_ASSERT_EQUAL_UINT8(0, cstdx_hash_map_get(&map, sv, &out));
  TEST_ASSERT_NULL(out);
}

static void regression_test__adding_elements_increment_counts(void)
{
  struct cstdx_hashmap_t map = {0};
  struct cstdx_hash_bucket_t buckets[64] = {0};
  TEST_ASSERT_EQUAL_UINT8(0, cstdx_hash_map_init(&map, buckets,  64));

  cstdx_string_view_t sv = cstdx_string_view_from_cstr("hello");
  cstdx_hash_map_put(&map, sv, NULL);

  TEST_ASSERT_EQUAL(1, map.count);
}
int main(void)
{
  UNITY_BEGIN();
  RUN_TEST(test_fails_to_init_if_size_is_not_power_of_two);
  RUN_TEST(test_can_fill_a_hash_map);
  RUN_TEST(test_get_on_an_empty_map_returns_zero);
  RUN_TEST(regression_test__adding_elements_increment_counts);
  return UNITY_END();
}

