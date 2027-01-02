#ifndef IDIOM_MEMORY_H
#define IDIOM_MEMORY_H

// This module provides the basic utilities related to memory management, the
// goal is to replace the string.h header and provide ways to abstract away the
// concept of a memory allocator.

#include <idiom/basic.h>

//============================================================================//
// Basic memory functions                                                     //
//============================================================================//

// Compares two bytes slices that are long at least 'bytes' and returns 0 if the
// slices are equal or a non zero value that represents the different between
// the two first different bytes in the slices
int MemoryCompare(const void *p1, const void *p2, size_t bytes);

// Checks if two memory regions are equal, same as using memcmp(...) == 0
bool MemoryEq(const void *p1, const void *p2, size_t bytes);
#define STRUCT_EQ(a, b) MemoryEq(a, b, sizeof(*(a)))

// Copies a bytes slice into another location, it assumes that dst has enough
// space to hold the number of bytes requested to be copied.
// It also assumes that the two memory regions do not overlap.
void *MemoryCopy(void *dst, const void *src, size_t bytes);
#define STRUCT_COPY(dst, src) MemoryCopy(dst, src, sizeof(*(dst)))

// Pretty much the same as memory copy but safe for overlapping memory regions
void *MemoryMove(void *dst, const void *src, size_t bytes);
#define STRUCT_MOVE(dst, src) MemoryMove(dst, src, sizeof(*(dst)))

// Sets all the bytes inside the slice to a desired value
void MemorySet(void *dst, unsigned char val, size_t bytes);
#define MEMORY_ZERO(dst, bytes) MemorySet(dst, 0, bytes)
#define STRUCT_ZERO(s) MEMORY_ZERO(s, sizeof(*(s)))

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
//
// returns NULL on failures (except for the dealloc path), when reallocating the
// block, the old block is still valid in case of failures
typedef struct Allocator {
  void *(*resize)(struct Allocator *self, void *ptr, size_t old_size,
      size_t new_size, size_t alignment);
} Allocator;

//============================================================================//
// Arena allocator                                                            // 
//============================================================================//

// An arena allocator (also called linear allocator) works by getting a memory
// region at startup and then gives out pieces by incrementing an internal value
// that counts how much memory we have given away to the program.
// This allocator has no way to free individual blocks so calling the free path
// of a resize function inside an allocator that was fetched from an arena is a
// no-op.
typedef struct Arena {
  Allocator base;
  void *buffer;
  size_t capacity;
  size_t used;
} Arena;

// This property has to hold in order to make sure the internal vtable works
// are expected.
STATIC_ASSERT(offsetof(Arena, base) == 0, CheckArenaFirstField);

// Sets up the arena with a caller owned buffer and capacity, returns kErrNone
// on success and kErrInvalidParam if you do not respect the contract below.
// - arena must be not NULL
// - buffer must be not NULL if capacity is not 0
ErrorCode ArenaInit(Arena *arena, void *buffer, size_t capacity);

// Allocates a new chunk of memory inside the arena, returns NULL on failure or
// invalid parameters being passed in.
// - arena must be not NULL
// - alignment must be a power of 2
void *ArenaPush(Arena *arena, size_t size, size_t alignment);

// Sets the internal pointer back to the beginning of the buffer, this can be
// used when we do not need the allocated chunks anymore and we are ok with them
// being overwritten
static inline void ArenaReset(Arena *arena)
{
  ASSERT(arena != NULL); arena->used = 0;
}

// Gets the internal pointer from the arena, this is how much we have allocated
// so far. we can use this to set the arena back once we are done with some temp
// allocations
static inline size_t ArenaCheckpoint(Arena *arena)
{
  ASSERT(arena != NULL); return arena->used;
}

// Sends the arena back to a valid marker, the marker has to be lower or equal
// to the current number of commited bytes
static inline void ArenaBackTo(Arena *arena, size_t marker)
{
  ASSERT(arena != NULL && marker <= arena->used); arena->used = marker;
}

#endif // IDIOM_MEMORY_H
