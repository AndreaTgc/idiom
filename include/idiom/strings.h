#ifndef IDIOM_STRINGS_H
#define IDIOM_STRINGS_H

#include <idiom/basic.h>

// These traits are used to describe what a char is, I decided to defined these
// because i just don't like ctype.h as a whole (it is also not guaranteed in
// freestanding implementations) so I just ended up rewriting a small set of
// functions i actually use.
// See CharTraitsTable to learn more about how these are used
typedef enum CharTrait {
  kCharTraitDigit = 1 << 0,
  kCharTraitUpper = 1 << 1,
  kCharTraitLower = 1 << 2,
  kCharTraitPrint = 1 << 3,
  kCharTraitHexNb = 1 << 4,
  kCharTraitSpace = 1 << 5,
  kCharTraitPunct = 1 << 6,
  kCharTraitAlpha = kCharTraitUpper | kCharTraitLower
} CharTrait;

// This table contains a trait mask for every char on the ASCII table, this is
// done because every check just becomes a load into the array and a bitwise and
// operation that is extremely fast.
extern const uint8_t CharTraitsTable[256];

#define CHAR_HAS_TRAIT(c, m) (CharTraitsTable[(unsigned char)(c)] & (m))

#define CHAR_IS_ALPHA(c) CHAR_HAS_TRAIT(c, kCharTraitAlpha)
#define CHAR_IS_HEXNB(c) CHAR_HAS_TRAIT(c, kCharTraitHexNb)
#define CHAR_IS_DIGIT(c) CHAR_HAS_TRAIT(c, kCharTraitDigit)
#define CHAR_IS_UPPER(c) CHAR_HAS_TRAIT(c, kCharTraitUpper)
#define CHAR_IS_LOWER(c) CHAR_HAS_TRAIT(c, kCharTraitLower)
#define CHAR_IS_PRINT(c) CHAR_HAS_TRAIT(c, kCharTraitPrint)
#define CHAR_IS_SPACE(c) CHAR_HAS_TRAIT(c, kCharTraitSpace)
#define CHAR_IS_PUNCT(c) CHAR_HAS_TRAIT(c, kCharTraitPunct)

static inline int CharToDigit(int c)
{
  ASSERT(CHAR_IS_DIGIT(c)); return c - '0';
}

static inline int CharToLower(int c)
{
  return CHAR_IS_UPPER(c) ? c + ('a' - 'A') : c;
}

static inline int CharToUpper(int c)
{
  return CHAR_IS_LOWER(c) ? c - ('a' - 'A') : c;
}

// Returns the number of bytes of the utf8 sequence at the start of the string
// or 0 if the byte sequence is not valid utf8
size_t Utf8SequenceLength(Str s);

// Function equivalent to strlen for freestanding builds. Returns the number of
// bytes in the string (0 if null)
size_t CStrLen(const char *cstr);

// Calculates the number of utf8 codepoints inside the string. If the string is
// not well formed it returns kErrCannotParse.
// Returns kErrInvalidParam on null pointers as parameters
ErrorCode CStrLenUtf8(const char *cstr, size_t *len);

// Converts a string view into the int value written into it. This returns an ok
// error code only when the entirety of the string view represents a valid int
// value.
// when this doesn't happen, the function returns an error code that describes
// the reason for the failure.
// - kErrInvalidParam -> malformed function params (out == NULL or invalid Str)
// - kErrOverflow -> int is too big
// - kErrUnderflow -> int is too small
// - kErrCannotParse -> the string view doesn't represent a numeric value
ErrorCode StrToInt(Str s, int *out);

// Calculates the number of utf8 codepoints inside the string view.
// If the string view is not well formed it returns kErrCannotParse.
// Returns kErrInvalidParam on null pointers as parameters
ErrorCode StrLenUtf8(Str s, size_t *len);

// These three functions are used for trimming whitespaces from the string view.
// Trim -> Both leading and trailing whitespaces
// TrimLeft -> Leading whitespaces
// TrimRight -> Trailing whitespaces
Str StrTrim(Str s); Str StrTrimLeft(Str s); Str StrTrimRight(Str s);

// Checks if two string views have the same content and length, case sensitive.
bool StrEq(Str a, Str b);

// Checks if b is a prefix of a, meaning if it has size lower or equalt to a and
// the contents of b sit at the beginning of a
bool StrStartsWith(Str a, Str b);

// Checks if b is a postfix of a, meaning if it has size lower or equalt to a and
// the contents of b sit at the end of a
bool StrEndsWith(Str a, Str b);

// Chops the string into two pieces, the return value is the part before c and
// the parameter gets modified in place to keep the portion after c
Str StrCut(Str *s, char c);

// Index of the first place where needle appears in s, or s.size if it doesn't.
// An empty needle is found at 0.
size_t StrFind(Str s, Str needle);

// Tries to find a char inside a string view, returns a value equal to s.size if
// the char is not found
size_t StrFindChar(Str s, char c);

// Like StrCut, but the separator is a string: returns what comes before it and
// leaves in s what comes after. If it isn't there (or is empty), returns
// everything and leaves s empty.
Str StrCutStr(Str *s, Str separator);

#endif // IDIOM_STRINGS_H
