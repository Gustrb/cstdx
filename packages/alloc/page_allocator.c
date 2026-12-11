#include <includes/page_allocator.h>

#include <sys/mman.h>

uint8_t cstdx_page_alloc(struct cstdx_page_block_t *block, size_t size)
{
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
  (void)block;
  return 0;
}
