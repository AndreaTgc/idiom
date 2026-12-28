#include <idiom/memory.h>

//============================================================================//
// Private helpers definition                                                 //
//============================================================================//

//============================================================================//
// Public interface implementation                                            //
//============================================================================//

bool MemoryEq(const void *p1, const void *p2, size_t bytes)
{
  const char *a = (const char *)p1;
  const char *b = (const char *)p2;
  for (size_t i = 0; i < bytes; i++) { if (a[i] != b[i]) { return false; } }
  return true;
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
// Private helpers implementation                                             //
//============================================================================//
