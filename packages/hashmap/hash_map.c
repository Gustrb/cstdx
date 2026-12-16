#include <includes/hashmap.h>

static inline uint8_t is_power_of_two(size_t s)
{
  return s != 0 && (s & (s - 1)) == 0;
}

uint8_t cstdx_hash_map_init(struct cstdx_hashmap_t *map, struct cstdx_hash_bucket_t *buckets, size_t capacity)
{
  if (!is_power_of_two(capacity))
  {
    return CSTDX_HASHMAP_ERR_INVALID_CAPACITY;
  }

  map->buckets = buckets;
  map->capacity = capacity;
  map->count = 0;
  return 0;
}

uint8_t cstdx_hash_map_get(const struct cstdx_hashmap_t *map, cstdx_string_view_t key, void **out)
{

  (void)map;
  (void)key;
  (void)out;
  return 0;
}

enum cstdx_hashmap_put_result_t cstdx_hash_map_put(struct cstdx_hashmap_t *map, cstdx_string_view_t key, void *value)
{
  (void)map;
  (void)key;
  (void)value;
  return CSTDX_HASH_FULL;
}
