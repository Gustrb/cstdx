#include "includes/string_view.h"
#include <includes/hashmap.h>
#include <stdint.h>
#include <string.h>

static inline uint8_t is_power_of_two(size_t s)
{
  return s != 0 && (s & (s - 1)) == 0;
}

size_t cstdx_fnv_hash(cstdx_string_view_t sv)
{
  const char *p = sv.base;
  unsigned long long h = 0xcbf29ce484222325ULL;
  uint64_t i;

  for (i = 0; i < sv.len; i++)
    h = (h ^ p[i]) * 0x100000001b3ULL;

  return h;
}

uint8_t cstdx_hash_map_init(struct cstdx_hashmap_t *map, struct cstdx_hash_bucket_t *buckets, size_t capacity)
{
  if (!is_power_of_two(capacity))
  {
    return CSTDX_HASHMAP_ERR_INVALID_CAPACITY;
  }

  memset(buckets, 0, capacity * sizeof(struct cstdx_hash_bucket_t));

  map->buckets = buckets;
  map->capacity = capacity;
  map->count = 0;
  return 0;
}

#define next_idx(map, idx) ((idx + 1) % map->capacity)

uint8_t cstdx_hash_map_get(const struct cstdx_hashmap_t *map, cstdx_string_view_t key, void **out)
{
  size_t idx = CSTDX_HASH_FUCTION(key) % map->capacity;
  size_t next = idx;
  do {
    
    if (map->buckets[next].occupied && cstdx_string_view_equals(map->buckets[next].key, key))
    {
      *out = map->buckets[next].value;
      return 1;
    }
    next = next_idx(map, next);
  } while (next != idx);
  return 0;
}

enum cstdx_hashmap_put_result_t cstdx_hash_map_put(struct cstdx_hashmap_t *map, cstdx_string_view_t key, void *value)
{
  if (map->count >= map->capacity)
    return CSTDX_HASH_FULL;

  size_t idx = CSTDX_HASH_FUCTION(key) % map->capacity;
  size_t next = idx;
  do
  {
    if (map->buckets[next].occupied && cstdx_string_view_equals(map->buckets[next].key, key))
    {
      map->buckets[next].value = value;
      return CSTDX_HASH_UPDATED;
    }
    if (!map->buckets[next].occupied)
    {
      map->buckets[next].occupied = 1;
      map->buckets[next].key = key;
      map->buckets[next].value = value;
      return CSTDX_HASH_INSERTED;
    }

    next = next_idx(map, next);
  } while (next != idx);

  return CSTDX_HASH_FULL;
}
