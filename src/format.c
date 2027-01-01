#include <idiom/format.h>
#include <idiom/strings.h>

//============================================================================//
// Private helpers definition                                                 //
//============================================================================//

typedef struct FmtOut {
  char *data;
  size_t length;
  size_t capacity;
  Writer *writer;
  ErrorCode error;
} FmtOut;

// Call this function when you have to write a format parameter into the string.
// Takes care of calling the correct function based on the type (we generate a
// switch statement automatically so we are guaranteed to use all of them)
static ErrorCode FmtParamDispatch(FmtOut *out, FmtArg arg);

// This macro generates a static function prototype for every possible
// type inside the list
// This forces us to have an implementation for each one of them, making sure we
// do not miss anything when adding features
// I also hate writing boilerplate and this is fun to me
#define XMACRO_FMTARGKIND_GENERATE_PRINT(x, y, z)                              \
  static ErrorCode FmtPrint##x(FmtOut *out, y val);
XMACRO_FMTARGKIND_LIST(XMACRO_FMTARGKIND_GENERATE_PRINT)
#undef XMACRO_FMTARGKIND_GENERATE_PRINT

// Writes a unsigned integer of a specific base inside the format buffer, this
// allows us to print decimals, binaries and hexadecimals now
static ErrorCode FmtWriteU64(FmtOut *out, uint64_t v, unsigned base,
    const char *prefix);

// Writes a generic slice of bytes into the format buffer. It's the underlying
// function that gets called by all the other ones.
static ErrorCode FmtWriteBytes(FmtOut *out, const char *bytes, size_t n);

// Writes a formatted string and the parameters into a buffer.
static ErrorCode FmtFormatOut(FmtOut *out, const char *fmt,
    const FmtArg *args, size_t nargs);

//============================================================================//
// Public interface implementation                                            //
//============================================================================//

size_t FmtCount(const char *fmt, const FmtArg *args, size_t nargs)
{
  FmtOut out = { 0 };
  if (fmt == NULL || (args == NULL && nargs != 0)) { return 0; }
  FmtFormatOut(&out, fmt, args, nargs);
  return out.length;
}

ErrorCode FmtBuffer(char *buff, size_t bufflen, const char *fmt,
    const FmtArg *args, size_t nargs)
{
  ErrorCode err = kErrNone;
  FmtOut out = { .data = buff, .length = 0, .capacity = bufflen - 1 };
  if (buff == NULL || fmt == NULL || (args == NULL && nargs != 0) ||
      bufflen == 0) {
    return kErrInvalidParam;
  }
  err = FmtFormatOut(&out, fmt, args, nargs);
  buff[out.length < out.capacity ? out.length : out.capacity] = '\0';
  return out.length > out.capacity ? kErrOverflow : err;
}

ErrorCode FmtWrite(Writer *w, const char *fmt, const FmtArg *args,
    size_t nargs)
{
  FmtOut out = { .writer = w };
  if (w == NULL || fmt == NULL || (args == NULL && nargs != 0)) {
    return kErrInvalidParam;
  }
  ErrorCode err = FmtFormatOut(&out, fmt, args, nargs);
  return out.error != kErrNone ? out.error : err;
}

//============================================================================//
// Private helpers implementation                                             //
//============================================================================//

static ErrorCode FmtParamDispatch(FmtOut *out, FmtArg arg)
{
  switch (arg.kind) {
#define XMACRO_FMTARGKIND_GENERATE_SWITCH(x, y, z)                             \
  case kFmt##x: { return FmtPrint##x(out, arg.as.z); }
    XMACRO_FMTARGKIND_LIST(XMACRO_FMTARGKIND_GENERATE_SWITCH)
#undef XMACRO_FMTARGKIND_GENERATE_SWITCH
    default: break;
  }
  return kErrInvalidParam;
}

static ErrorCode FmtPrintInt(FmtOut *out, int64_t val)
{
  uint64_t magnitude = val < 0 ? (uint64_t)(-(val + 1)) + 1 : (uint64_t)val;
  return FmtWriteU64(out, magnitude, 10, val < 0 ? "-" : "");
}

static ErrorCode FmtPrintUInt(FmtOut *out, uint64_t val)
{
  return FmtWriteU64(out, val, 10, "");
}

static ErrorCode FmtPrintCStr(FmtOut *out, const char *val)
{
  Str s;
  if (val == NULL) { s.data = "(null)", s.size = sizeof("(null)") - 1; }
  else { s.data = val; s.size = CStrLen(val); }
  return FmtPrintStr(out, s);
}

static ErrorCode FmtPrintStr(FmtOut *out, Str val)
{
  if (val.data == NULL && val.size != 0) { return kErrInvalidParam; }
  return FmtWriteBytes(out, val.data, val.size);
}

static ErrorCode FmtPrintBool(FmtOut *out, bool val)
{
  return FmtPrintCStr(out, val ? "true" : "false");
}

static ErrorCode FmtPrintPtr(FmtOut *out, const void *val)
{
  return FmtWriteU64(out, (uint64_t)(uintptr_t)val, 16, "0x");
}

static ErrorCode FmtPrintChar(FmtOut *out, char val)
{
  return FmtPrintStr(out, ((Str) { &val, 1 }));
}

static ErrorCode FmtPrintHex(FmtOut *out, uint64_t val)
{
  return FmtWriteU64(out, val, 16, "0x");
}

static ErrorCode FmtPrintBits(FmtOut *out, uint64_t val)
{
  return FmtWriteU64(out, val, 2, "0b");
}

static ErrorCode FmtPrintFloat(FmtOut *out, double val)
{
  UNUSED(out); UNUSED(val);
  return kErrCannotParse;
}

static ErrorCode FmtWriteU64(FmtOut *out, uint64_t v, unsigned base,
    const char *prefix)
{
  size_t n = 0;
  char digits[64];
  const char *chars = "0123456789abcdef";

  do {
    digits[sizeof(digits) - 1 - n++] = chars[v % base];
    v /= base;
  } while (v != 0);
  FmtWriteBytes(out, prefix, CStrLen(prefix));
  return FmtWriteBytes(out, digits + sizeof(digits) - n, n);
}

static ErrorCode FmtWriteBytes(FmtOut *out, const char *bytes, size_t n)
{
  if (out == NULL || (bytes == NULL && n != 0)) { return kErrInvalidParam; }
  if (out->writer != NULL) {
    if (out->error == kErrNone) {
      out->error = WriterWrite(out->writer, bytes, n);
    }
    return kErrNone;
  }
  for (size_t i = 0; i < n && out->length + i < out->capacity; i++) {
    out->data[out->length + i] = bytes[i];
  }

  out->length += n;
  return kErrNone;
}

static ErrorCode FmtFormatOut(FmtOut *out, const char *fmt, const FmtArg *args,
    size_t nargs)
{
  const char *p = fmt;
  size_t next = 0;
  bool bad = false;
  while (*p != '\0') {
    const char *text = p;
    while (*p != '\0' && *p != '{' && *p != '}') { p++; }
    FmtWriteBytes(out, text, (size_t)(p - text));
    if (*p == '\0') { break; }

    if (p[0] == p[1]) {
      FmtWriteBytes(out, p, 1);
      p += 2;
    } else if (*p == '}') {
      FmtWriteBytes(out, "}!", 2);
      p++;
      bad = true;
    } else if (p[1] == '}') {
      if (next >= nargs || FmtParamDispatch(out, args[next]) != kErrNone) {
        FmtWriteBytes(out, "{!}", 3);
        bad = true;
      }
      if (next < nargs) { next++; }
      p += 2;
    } else {
      const char *inside = ++p;
      while (*p != '\0' && *p != '}') { p++; }
      FmtWriteBytes(out, "{!", 2);
      FmtWriteBytes(out, inside, (size_t)(p - inside));
      if (*p == '}') {
        FmtWriteBytes(out, "}", 1);
        p++;
      }
      bad = true;
    }
  }
  if (next < nargs) { bad = true; }
  return bad ? kErrInvalidParam : kErrNone;
}
