#ifndef IDIOM_BASIC_H
#define IDIOM_BASIC_H

// All these standard header are guaranteed to be found in freestanding contexts
// and allow us to skip defining fixed width integers, booleans and so on.
#include <stdint.h>
#include <stddef.h>
#include <limits.h>
#include <stdbool.h>

#define STATIC_ASSERT(cond, msg) typedef int StaticAssert_##msg[(cond) ? 1 : -1]

#ifdef BUILD_RELEASE
  #define ASSERT(c) ((void)(c))
#else
  // For non release builds, the user has to provide their own implementation of
  // the assertion failure.
  #define ASSERT(c) ((c) ? (void)0 : AssertFailure(#c, __FILE__, __LINE__))
#endif

// Returns the length on an array that has a number of items that is known at
// compile time. Needed to avoid writing that size constant in different places
#define ARRAY_COUNT(x) ((sizeof(x)) / sizeof((x)[0]))

// Marks an expression as unused but still evaluates it. Useful for function
// parameters and unused return values
#define UNUSED(expr) ((void)(expr))

// This function is meant to be user defined depending on the system they are
// running on.
// It should generally halt the program execution due to an error but how that
// is implemented is completely up to the user
#if defined(__GNUC__)
__attribute__((noreturn))
#endif // __GNUC__
void AssertFailure(const char *cond, const char *file, size_t line);

// This xmacro is used to geenrate the utilities related to error reporting.
// Each entry of this table is converted to an error enum and this whole list is
// used to generate code (switch statements, strings etc) in a way that allows
// us to avoid modifying the code once we add a new entry
#define XMACRO_ERRORCODE_LIST(X)                                               \
  X(None)                                                                      \
  X(Overflow)                                                                  \
  X(Underflow)                                                                 \
  X(DivByZero)                                                                 \
  X(OutOfMemory)                                                               \
  X(InvalidParam)                                                              \
  X(CannotParse)                                                               \
  X(DoNotExist)                                                                \
  X(EndOfFile)                                                                 \
  X(WouldBlock)                                                                \
  X(IO)

typedef enum ErrorCode {
#define XMACRO_ERRORCODE_GENERATE_NAME(x) kErr##x,
  XMACRO_ERRORCODE_LIST(XMACRO_ERRORCODE_GENERATE_NAME)
#undef XMACRO_ERRORCODE_GENERATE_NAME 
  kErrorCodeCount
} ErrorCode;

// String representation of the error codes that gets generated from the xmacro
// list so it's guaranteed to always be aligned with the new error codes
extern const char *const ErrorCodeNames[kErrorCodeCount];

// This type is a simple non owning string view that is best suited for when you
// have no reason to hold multiple allocations for taking chunks of an already
// existing string.
// The functions for this type are in the string specific module, the type sits
// here merely because a lot of other modules might require this and i do not
// want them to depend on the string module entirely in the header.
typedef struct Str {
  const char *data;
  size_t size;
} Str;

// Generates a string view literal from a string literal, it's guaranteed not to
// work with non compile time string literals so we shouldn't have any issue due
// to the sizeof
#define STR_LIT(x) ((Str) STR_STATIC(x))
#define STR_STATIC(x) { ""x, sizeof(x) - 1 }

#endif // IDIOM_BASIC_H
