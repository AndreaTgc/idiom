#ifndef IDIOM_FORMAT_H
#define IDIOM_FORMAT_H

#include <idiom/basic.h>
#include <idiom/io.h>

// This xmacro table is the source of truth for all the code generation below.
// An entry is made of the formatter type name, the actual value type and the
// field name for the union you'll see below.
// From this table we are able, with different xmacros, to generate most of the
// boilerplate for this module and make sure that everything is up to date when
// we add a new entry
#define XMACRO_FMTARGKIND_LIST(X)                                              \
  X(Int,   int64_t,         i)                                                 \
  X(UInt,  uint64_t,        u)                                                 \
  X(CStr,  const char *, cstr)                                                 \
  X(Str,   Str,          strv)                                                 \
  X(Bool,  bool,            b)                                                 \
  X(Ptr,   const void *,  ptr)                                                 \
  X(Char,  char,            c)                                                 \
  X(Hex,   uint64_t,      hex)                                                 \
  X(Bits,  uint64_t,      bin)                                                 \
  X(Float, double,          f) 

// The format kind is used to dispatch to the correct formatting function. This
// way we do not have to specify the type of argument like we do with printf
// but it is declared when passing the argument itself.
typedef enum FmtArgKind {
#define XMACRO_FMTARGKIND_GENERATE_NAME(x, y, z) kFmt##x,
  XMACRO_FMTARGKIND_LIST(XMACRO_FMTARGKIND_GENERATE_NAME)
#undef XMACRO_FMTARGKIND_GENERATE_NAME
    kFmtArgKindCount
} FmtArgKind;

// This type defines the full format argument, it's a simple tagged enum that
// we use to get the value out while we write the buffers with the functions
// below.
typedef struct FmtArg {
  FmtArgKind kind;
  union {
#define XMACRO_FMTARGKIND_GENERATE_FIELDS(x, y, z) y z;
    XMACRO_FMTARGKIND_LIST(XMACRO_FMTARGKIND_GENERATE_FIELDS)
#undef XMACRO_FMTARGKIND_GENERATE_FIELDS
  } as;
} FmtArg;

// This xmacro generates a "constructor" function for every declared format type
// such that we are guaranteed not to miss them when we add some new ones
#define XMACRO_FMTARGKIND_GENERATE_FUNCS(x, y, z)                              \
  static inline FmtArg FmtMake##x(y val)                                       \
  { return (FmtArg) { .kind = kFmt##x, .as.z = val }; }

XMACRO_FMTARGKIND_LIST(XMACRO_FMTARGKIND_GENERATE_FUNCS)
#undef XMACRO_FMTARGKIND_GENERATE_FUNCS

#define FMT_ARGS_EXPAND(...)                                                   \
  ((const FmtArg[]) { __VA_ARGS__ }),                                          \
  (sizeof((const FmtArg[]) { __VA_ARGS__ }) / sizeof(FmtArg))

// Counts the required characters for a given formatting string and arguments,
// this allows for precise allocations whenever we do not know how much memory
// we want to allocate
size_t FmtCount(const char *fmt, const FmtArg *args, size_t nargs);
#define FMT_COUNT(fmt, ...) FmtCount(fmt, FMT_ARGS_EXPAND(__VA_ARGS__))

// Expands a formatted string into the buffer (writes at most bufflen - 1) bytes
// and returns kErrNone if everything went smoothly.
ErrorCode FmtBuffer(char *buff, size_t bufflen, const char *fmt,
    const FmtArg *args, size_t nargs);
#define FMT_BUFF(b, l, f, ...) FmtBuffer(b, l, f, FMT_ARGS_EXPAND(__VA_ARGS__))

ErrorCode FmtWrite(Writer *w, const char *fmt, const FmtArg *args,
    size_t nargs);
#define FMT_WRITE(w, f, ...) FmtWrite(w, f, FMT_ARGS_EXPAND(__VA_ARGS__))

#endif // IDIOM_FORMAT_H
