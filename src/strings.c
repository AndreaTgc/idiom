#include <idiom/strings.h>
#include <idiom/memory.h>
#include <idiom/mathematics.h>

//============================================================================//
// Char handling module                                                       //
//============================================================================//

//============================================================================//
// Public interface implementation                                            //
//============================================================================//

const uint8_t CharTraitsTable[256] = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x20, 0x20,
  0x20, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x28, 0x48, 0x48, 0x48,
  0x48, 0x48, 0x48, 0x48, 0x48, 0x48, 0x48, 0x48, 0x48, 0x48, 0x48, 0x48,
  0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x19, 0x48, 0x48,
  0x48, 0x48, 0x48, 0x48, 0x48, 0x1a, 0x1a, 0x1a, 0x1a, 0x1a, 0x1a, 0x0a,
  0x0a, 0x0a, 0x0a, 0x0a, 0x0a, 0x0a, 0x0a, 0x0a, 0x0a, 0x0a, 0x0a, 0x0a,
  0x0a, 0x0a, 0x0a, 0x0a, 0x0a, 0x0a, 0x0a, 0x48, 0x48, 0x48, 0x48, 0x48,
  0x48, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c,
  0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c,
  0x0c, 0x0c, 0x0c, 0x48, 0x48, 0x48, 0x48, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00,
};

//============================================================================//
// String module                                                              //
//============================================================================//

//============================================================================//
// Public interface implementation                                            //
//============================================================================//

size_t Utf8SequenceLength(Str s)
{
  const uint8_t *p = (const uint8_t *)s.data;
  size_t n;
  size_t i;
  if (s.size == 0) { return 0; }
  if (p[0] < 0x80) { return 1; }
  if (p[0] < 0xC2) { return 0; } 
  n = p[0] < 0xE0 ? 2 : p[0] < 0xF0 ? 3 : p[0] < 0xF5 ? 4 : 0;
  if (n == 0 || n > s.size) { return 0; } 
  for (i = 1; i < n; ++i) {
    if ((p[i] & 0xC0) != 0x80) { return 0; }
  }
  if ((p[0] == 0xE0 && p[1] < 0xA0) || (p[0] == 0xED && p[1] >= 0xA0) ||
      (p[0] == 0xF0 && p[1] < 0x90) || (p[0] == 0xF4 && p[1] >= 0x90)) {
    return 0;
  }
  return n;
}

size_t CStrLen(const char *cstr)
{
  size_t l = 0;
  if (!cstr) { return 0; }
  while (*cstr++) { l++; }
  return l;
}

ErrorCode CStrLenUtf8(const char *cstr, size_t *length)
{
  Str s;
  if (cstr == NULL || length == NULL) { return kErrInvalidParam; }
  s.data = cstr;
  s.size = CStrLen(cstr);
  return StrLenUtf8(s, length);
}

ErrorCode StrToInt(Str s, int *out)
{
  size_t index = 0;
  int accumulator = 0;
  bool negative = false;
  ErrorCode err = kErrNone;

  if (out == NULL || (s.data == NULL && s.size != 0) || s.size == 0) {
    return kErrInvalidParam;
  }

  if (s.data[index] == '-') { negative = true; index = 1; }
  else if (s.data[index] == '+') { index = 1; }
  if (index == s.size) { return kErrCannotParse; }

  for (; index < s.size; index++) {
    if (!CHAR_IS_DIGIT(s.data[index])) { return kErrCannotParse; }
    err = CheckedMulInt(accumulator, 10, &accumulator);
    if (err != kErrNone) { return err; }
    err = negative
      ? CheckedSubInt(accumulator, CharToDigit(s.data[index]), &accumulator)
      : CheckedAddInt(accumulator, CharToDigit(s.data[index]), &accumulator);
    if (err != kErrNone) { return err; }
  }
  *out = accumulator;
  return err;
}

ErrorCode StrLenUtf8(Str s, size_t *length)
{
  size_t count = 0;
  if (length == NULL || (s.data == NULL && s.size > 0)) {
    return kErrInvalidParam;
  }
  while (s.size > 0) {
    size_t n = Utf8SequenceLength(s);
    if (n == 0) { return kErrCannotParse; }
    s.data += n;
    s.size -= n;
    ++count;
  }
  *length = count;
  return kErrNone;
}

Str StrTrim(Str s)
{
  Str v = StrTrimLeft(s);
  return StrTrimRight(v);
}

Str StrTrimLeft(Str s)
{
  while (s.size > 0 && CHAR_IS_SPACE(s.data[0])) { s.size--; s.data++; }
  return s;
}

Str StrTrimRight(Str s)
{
  while (s.size > 0 && CHAR_IS_SPACE(s.data[s.size - 1])) { s.size--; } 
  return s;
}

bool StrEq(Str a, Str b)
{
  return a.size == b.size && MemoryEq(a.data, b.data, a.size); 
}

bool StrStartsWith(Str a, Str b)
{
  return a.size >= b.size && MemoryEq(a.data, b.data, b.size);
}

bool StrEndsWith(Str a, Str b)
{
  return a.size >= b.size && MemoryEq(a.data + a.size - b.size, b.data, b.size);
}

Str StrCut(Str *s, char c)
{
  Str head = { s->data, 0 };
  while (head.size < s->size && s->data[head.size] != c) { head.size++; }
  if (head.size == s->size) {
    s->data += s->size;
    s->size = 0;
  } else {
    s->data += head.size + 1;
    s->size -= head.size + 1;
  }
  return head;
}

size_t StrFind(Str s, Str needle)
{
  if (needle.size > s.size) { return s.size; }
  for (size_t i = 0; i <= s.size - needle.size; i++) {
    if (MemoryEq(s.data + i, needle.data, needle.size)) { return i; }
  }
  return s.size;
}

size_t StrFindChar(Str s, char c)
{
  size_t i = 0;
  for (; i < s.size; i++) { if (s.data[i] == c) { break; } }
  return i;
}

Str StrCutStr(Str *s, Str separator)
{
  size_t at = separator.size > 0 ? StrFind(*s, separator) : s->size;
  size_t skip = at < s->size ? at + separator.size : s->size;
  Str head = { s->data, at };
  s->data += skip;
  s->size -= skip;
  return head;
}
