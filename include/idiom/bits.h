#ifndef IDIOM_BITS_H
#define IDIOM_BITS_H

#include <idiom/basic.h>

// Returns a 32 bits mask where the only high bit is the one at the requested
// index
static inline uint32_t AsBit32(unsigned idx)
{
  ASSERT(idx < 32); return ((uint32_t)1 << idx);
}

// Returns a 32 bits mask where the 'width' lowest bits are high and the rest
// are low
static inline uint32_t BitMask32(unsigned width)
{
  ASSERT(width <= 32); return width >= 32 ? UINT32_MAX : (1u << width) - 1;
}

static inline bool CheckBit32(uint32_t mask, unsigned bit)
{
  return (mask & ((uint32_t)1 << bit)); 
}

static inline uint32_t ToggleBit32(uint32_t mask, unsigned bit)
{
  return (mask ^ ((uint32_t)1 << bit)); 
}

static inline uint32_t SetBit32(uint32_t mask, unsigned bit)
{
  return (mask | ((uint32_t)1 << bit)); 
}

static inline uint32_t ClearBit32(uint32_t mask, unsigned bit)
{
  return (mask & ~((uint32_t)1 << bit)); 
}

static inline int Clz32(uint32_t x)
{
  int n = 0;
  if (x == 0) { return 32; }
  if ((x >> 16) == 0) { n += 16; x <<= 16; }
  if ((x >> 24) == 0) { n += 8; x <<= 8; }
  if ((x >> 28) == 0) { n += 4; x <<= 4; }
  if ((x >> 30) == 0) { n += 2; x <<= 2; }
  if ((x >> 31) == 0) { n += 1; }
  return n;
}

static inline int Ctz32(uint32_t x)
{
  if (x == 0) { return 32; }
  return 31 - Clz32(x & (~x + 1));
}

static inline int Clz64(uint64_t x)
{
  uint32_t high = (uint32_t)(x >> 32);
  return high != 0? Clz32(high) : 32 + Clz32((uint32_t)(x));
}

static inline int Ctz64(uint64_t x)
{
  uint32_t low = (uint32_t)(x);
  return low ? Ctz32(low) : 32 + Ctz32((uint32_t)(x >> 32));
}

#endif // IDIOM_BITS_H
