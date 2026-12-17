#ifndef CSTDX_PAGE_ALLOCATOR_H
#define CSTDX_PAGE_ALLOCATOR_H

#include <stddef.h>
#include <stdint.h>

struct cstdx_page_block_t {
  void *base;
  size_t len;
};


#define CSTDX_PAGE_ERR_FAILED_TO_MMAP  1
#define CSTDX_PAGE_ERR_FAILED_TO_UNMAP 2

uint8_t cstdx_page_alloc(struct cstdx_page_block_t *block, size_t size);
uint8_t cstdx_page_free(struct cstdx_page_block_t *block);

#endif
