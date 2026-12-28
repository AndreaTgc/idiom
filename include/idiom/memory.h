#ifndef IDIOM_MEMORY_H
#define IDIOM_MEMORY_H

#include <idiom/basic.h>

//============================================================================//
// Basic memory functions                                                     //
//============================================================================//

// Checks if two memory regions are equal, same as using memcmp(...) == 0
bool MemoryEq(const void *p1, const void *p2, size_t bytes);

// Copies a bytes slice into another location, it assumes that dst has enough
// space to hold the number of bytes requested to be copied.
// It also assumes that the two memory regions do not overlap.
void *MemoryCopy(void *dst, const void *src, size_t bytes);
#define STRUCT_COPY(dst, src) MemoryCopy(dst, src, sizeof(*dst))

void *MemoryMove(void *dst, const void *src, size_t bytes);

// Sets all the bytes inside the slice to a desired value
void MemorySet(void *dst, unsigned char val, size_t bytes);
#define MEMORY_ZERO(dst, bytes) MemorySet(dst, 0, bytes)

//============================================================================//
// Generic allocator interface                                                //
//============================================================================//

// The allocator interface is simply a vtable with a single function that takes
// care of handling the different memory operations based on the parameters you
// pass into it.
// - ptr == NULL -> allocates new_size with alignment (must be power of two) and
//   checks that you correctly passed old_size = 0
// - ptr != NULL && new_size != 0 -> reallocates the memory block by growing it
//   or shrinking it depending on the two sizes
// - ptr != NULL && new_size == 0 -> deallocates the memory block
typedef struct Allocator {
  void *(*resize)(struct Allocator *self, void *ptr, size_t old_size,
      size_t new_size, size_t alignment);
} Allocator;

//============================================================================//
// Arena allocator                                                            // 
//============================================================================//

typedef struct Arena {
  void  *buffer;
  size_t capacity;
  size_t used;
} Arena;

#endif // IDIOM_MEMORY_H
