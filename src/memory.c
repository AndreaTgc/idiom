#include <idiom/memory.h>

//============================================================================//
// Basic memory functions                                                     //
//============================================================================//

//============================================================================//
// Public interface implementation                                            //
//============================================================================//

int MemoryCompare(const void *p1, const void *p2, size_t bytes)
{
  const unsigned char *a = (const unsigned char *)p1;
  const unsigned char *b = (const unsigned char *)p2;
  for (size_t i = 0; i < bytes; i++) {
    if (a[i] != b[i]) { return a[i] - b[i]; }
  }
  return 0;
}

bool MemoryEq(const void *p1, const void *p2, size_t bytes)
{
  return MemoryCompare(p1, p2, bytes) == 0;
}

void *MemoryCopy(void *dst, const void *src, size_t bytes)
{
  char *a = (char *)dst;
  const char *b = (const char *)src;
  for (size_t i = 0; i < bytes; i++) { a[i] = b[i]; }
  return dst;
}

void *MemoryMove(void *dst, const void *src, size_t bytes)
{
  char *d = (char *)dst;
  const char *s = (const char *)src;
  if ((uintptr_t)d <= (uintptr_t)s) {
    for (size_t i = 0; i < bytes; i++) { d[i] = s[i]; }
  } else {
    for (size_t i = bytes; i > 0; i--) { d[i - 1] = s[i - 1]; }
  }
  return dst;
}

void MemorySet(void *dst, unsigned char val, size_t bytes)
{
  unsigned char *a = (unsigned char *)dst;
  for (size_t i = 0; i < bytes; i++) { a[i] = val; }
}

//============================================================================//
// Arena allocator module                                                     //
//============================================================================//

//============================================================================//
// Private helpers definition                                                 //
//============================================================================//

static void *ArenaResizeImpl(Allocator *self, void *ptr, size_t old_size,
    size_t new_size, size_t alignment);

//============================================================================//
// Public interface implementation                                            //
//============================================================================//

ErrorCode ArenaInit(Arena *arena, void *buffer, size_t capacity)
{
  if (arena == NULL || (buffer == NULL && capacity != 0)) {
      return kErrInvalidParam;
  }
  STRUCT_ZERO(arena);
  arena->base.resize = ArenaResizeImpl;
  arena->used = 0;
  arena->capacity = capacity;
  arena->buffer = buffer;
  return kErrNone;
}

void *ArenaPush(Arena *arena, size_t size, size_t alignment)
{
    if (arena == NULL) { return NULL; }
    return ArenaResizeImpl(&arena->base, NULL, 0, size, alignment);
}

//============================================================================//
// Private helpers implementation                                             //
//============================================================================//

static void *ArenaResizeImpl(Allocator *self, void *ptr, size_t old_size,
    size_t new_size, size_t alignment)
{
  Arena *arena = (Arena *)self;
  if (arena == NULL) { return NULL; }
  if (alignment == 0 || (alignment & (alignment - 1)) != 0) { return NULL; }

  // Deallocate path, the arena can't free individual blocks so let's not do
  // this at all
  if (new_size == 0) { return NULL; }

  if (ptr == NULL) {
    // We are trying to allocate why do we have an old size?
    if (old_size != 0) { return NULL; }
    // Allocate path, skip to the next aligned address and check if we have
    // enough memory left
    size_t room = arena->capacity - arena->used;
    uintptr_t next = (uintptr_t)arena->buffer + arena->used;
    size_t padding = (0 - next) & (alignment - 1);
    if (padding > room || new_size > room - padding) { return NULL; }
    void *ret = (char *)arena->buffer + arena->used + padding;
    arena->used += padding + new_size;
    return ret;
  }

  // Shrinking, the block can stay where it is
  if (new_size <= old_size) { return ptr; }
  // Growing, we just try calling this function recursively with a NULL pointer
  // to get a new block of memory and return it
  void *resized = ArenaResizeImpl(self, NULL, 0, new_size, alignment);
  if (resized != NULL) { MemoryCopy(resized, ptr, old_size); }
  return resized;
}
