#pragma once
#include <stddef.h>

// - alloc fail returns NULL
// - failed realloc leaves the original allocation intact
// - alloc provide suitable alignment for any vm object
// - alloc and realloc sizes are always nonzero
// - realloc and free always receive non-NULL
typedef struct me_alloc_t {
  void* (*alloc)(void* pl, size_t size);
  void* (*realloc)(void* pl, void* ptr, size_t oldsize, size_t newsize);
  void (*free)(void* pl, void* ptr, size_t size);
  void* pl;
} me_alloc_t;

#if !defined(ME_NO_LIBC_ALLOCATOR) && !(defined(__STDC_HOSTED__) && (__STDC_HOSTED__ == 0))
#include <stdlib.h>

static inline void* me_alloc_libc_alloc(void* pl, size_t size) {
  (void)pl;
  return malloc(size);
}
static inline void* me_alloc_libc_realloc(void* pl, void* ptr, size_t oldsize, size_t newsize) {
  (void)pl;
  (void)oldsize;
  return realloc(ptr, newsize);
}
static inline void me_alloc_libc_free(void* pl, void* ptr, size_t size) {
  (void)pl;
  (void)size;
  free(ptr);
}

static const me_alloc_t me_alloc_libc = (me_alloc_t){
  .alloc = me_alloc_libc_alloc,
  .realloc = me_alloc_libc_realloc,
  .free = me_alloc_libc_free,
  .pl = NULL,
};

#endif
