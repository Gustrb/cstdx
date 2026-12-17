#ifndef CSTDX_HASHMAP_H
#define CSTDX_HASHMAP_H

#include <stddef.h>
#include <stdint.h>
#include <includes/string_view.h>

struct cstdx_hash_bucket_t {
  uint8_t occupied;
  cstdx_string_view_t key;
  void *value;
};

struct cstdx_hashmap_t {
  struct cstdx_hash_bucket_t *buckets;
  size_t capacity;
  size_t count;
};

enum cstdx_hashmap_put_result_t : uint8_t {
  CSTDX_HASH_INSERTED,
  CSTDX_HASH_UPDATED,
  CSTDX_HASH_FULL,
};

#ifndef CSTDX_HASH_FUNCTION
#define CSTDX_HASH_FUCTION cstdx_fnv_hash

size_t cstdx_fnv_hash(cstdx_string_view_t sv);
#endif

#define CSTDX_HASHMAP_ERR_INVALID_CAPACITY 1

uint8_t cstdx_hash_map_init(struct cstdx_hashmap_t *map, struct cstdx_hash_bucket_t *buckets, size_t capacity);
uint8_t cstdx_hash_map_get(const struct cstdx_hashmap_t *map, cstdx_string_view_t key, void **out);
enum cstdx_hashmap_put_result_t cstdx_hash_map_put(struct cstdx_hashmap_t *map, cstdx_string_view_t key, void *value);

#endif
