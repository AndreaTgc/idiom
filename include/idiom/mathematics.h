#ifndef IDIOM_MATHEMATICS_H
#define IDIOM_MATHEMATICS_H

#include <idiom/basic.h>

//============================================================================//
// Checked math operations                                                    //
//============================================================================//

// This table, alongside the one for signed types, is used to generate the full
// set of safe math functions that check the limits for addition, subtraction
// and multiplication.
#define XMACRO_UNSIGNED_TYPES_LIST(X)                                          \
  X(U8,   uint8_t,   UINT8_MAX)                                                \
  X(U16,  uint16_t, UINT16_MAX)                                                \
  X(U32,  uint32_t, UINT32_MAX)                                                \
  X(U64,  uint64_t, UINT64_MAX)                                                \
  X(Size, size_t,     SIZE_MAX)

// Same as the one for usigned types, used to generate the safe math functions
#define XMACRO_SIGNED_TYPES_LIST(X)                                            \
  X(Int,  int,      INT_MIN,     INT_MAX)                                      \
  X(I8,   int8_t,   INT8_MIN,   INT8_MAX)                                      \
  X(I16,  int16_t,  INT16_MIN, INT16_MAX)                                      \
  X(I32,  int32_t,  INT32_MIN, INT32_MAX)                                      \
  X(I64,  int64_t,  INT64_MIN, INT64_MAX)                                      \

// Xmacro that generates the checked math functions for any given unsigned type
// defined in the table above
#define XMACRO_UNSIGNED_TYPES_GENERATE_FUNCS(name, type, max)                  \
  static inline ErrorCode CheckedAdd##name(type a, type b, type *out)          \
  {                                                                            \
    if (out == NULL) { return kErrInvalidParam; }                              \
    if (a > max - b) { return kErrOverflow; }                                  \
    *out = a + b;                                                              \
    return kErrNone;                                                           \
  }                                                                            \
                                                                               \
  static inline ErrorCode CheckedSub##name(type a, type b, type *out)          \
  {                                                                            \
    if (out == NULL) { return kErrInvalidParam; }                              \
    if (a < b) { return kErrUnderflow; }                                       \
    *out = a - b;                                                              \
    return kErrNone;                                                           \
  }                                                                            \
                                                                               \
  static inline ErrorCode CheckedMul##name(type a, type b, type *out)          \
  {                                                                            \
    if (out == NULL) { return kErrInvalidParam; }                              \
    if (b != 0 && a > max / b) { return kErrOverflow; }                        \
    *out = a * b;                                                              \
    return kErrNone;                                                           \
  }                                                                            \

// Xmacro that generates the checked math functions for any given signed type
// defined in the table above
#define XMACRO_SIGNED_TYPES_GENERATE_FUNCS(name, type, min, max)               \
  static inline ErrorCode CheckedAdd##name(type a, type b, type *out)          \
  {                                                                            \
    if (out == NULL) { return kErrInvalidParam; }                              \
    if (b > 0 && a > max - b) { return kErrOverflow; }                         \
    if (b < 0 && a < min - b) { return kErrUnderflow; }                        \
    *out = (type)(a + b);                                                      \
    return kErrNone;                                                           \
  }                                                                            \
                                                                               \
  static inline ErrorCode CheckedSub##name(type a, type b, type *out)          \
  {                                                                            \
    if (out == NULL) { return kErrInvalidParam; }                              \
    if (b < 0 && a > max + b) { return kErrOverflow; }                         \
    if (b > 0 && a < min + b) { return kErrUnderflow; }                        \
    *out = (type)(a - b);                                                      \
    return kErrNone;                                                           \
  }                                                                            \
                                                                               \
  static inline ErrorCode CheckedMul##name(type a, type b, type *out)          \
  {                                                                            \
    if (out == NULL) { return kErrInvalidParam; }                              \
    if (a > 0) {                                                               \
      if (b > 0 && a > max / b) { return kErrOverflow; }                       \
      if (b < 0 && b < min / a) { return kErrUnderflow; }                      \
    } else if (a < 0) {                                                        \
      if (b > 0 && a < min / b) { return kErrUnderflow; }                      \
      if (b < 0 && b < max / a) { return kErrOverflow; }                       \
    }                                                                          \
    *out = (type)(a * b);                                                      \
    return kErrNone;                                                           \
  }

XMACRO_UNSIGNED_TYPES_LIST(XMACRO_UNSIGNED_TYPES_GENERATE_FUNCS)
XMACRO_SIGNED_TYPES_LIST(XMACRO_SIGNED_TYPES_GENERATE_FUNCS)
#undef XMACRO_UNSIGNED_TYPES_GENERATE_FUNCS
#undef XMACRO_SIGNED_TYPES_GENERATE_FUNCS


#endif // IDIOM_MATHEMATICS_H
