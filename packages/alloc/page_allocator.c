#include <includes/page_allocator.h>
#include <sys/mman.h>

static inline uint8_t is_power_of_two(size_t s)
{
  return s != 0 && (s & (s - 1)) == 0;
}

static size_t find_next_power_of_two(size_t n)
{
  size_t a = 1;
  while (a < n)
  {
    if (a > SIZE_MAX / 2)
    {
      return 0;
    }
    a *= 2;
  }
  return a;
}

uint8_t cstdx_page_alloc(struct cstdx_page_block_t *block, size_t size)
{
  if (!is_power_of_two(size))
  {
    size = find_next_power_of_two(size);
  }

  void *mapping = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (mapping == MAP_FAILED)
  {
    return CSTDX_PAGE_ERR_FAILED_TO_MMAP;
  }

  block->len  = size;
  block->base = mapping;
  return 0;
}

uint8_t cstdx_page_free(struct cstdx_page_block_t *block)
{

  if (block->base == NULL) return 0;

  if (munmap(block->base, block->len) != 0)
  {
    return CSTDX_PAGE_ERR_FAILED_TO_UNMAP;
  }

  block->base = NULL;
  block->len  = 0;
  return 0;
}
