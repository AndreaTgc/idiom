#ifndef IDIOM_INI_H
#define IDIOM_INI_H

#include <idiom/basic.h>
#include <idiom/io.h>
#include <idiom/strings.h>

// This enum denotes the two possible types of objects that can be found inside
// an ini file.
// A section is defined by the syntax [<section_name>]
// A pair is defined by the syntax key = value
typedef enum IniObjType { kIniSection = 0, kIniPair = 1 } IniObjType;

// This struct simply represents a generic ini object that can be a section or a
// pair.
// The fields of 'as' you can access are defined by the type field.
typedef struct IniObj {
  IniObjType type;
  union {
    Str section;
    struct {
      Str key, value;
      size_t sect_id; // an index into the array that contains the section obj
    } pair;
  } as;
} IniObj;

// Parses an ini string and puts the parsed objects into the objs array up to
// n_objs. If the ini syntax is not correct it returns kErrCannotParse and if
// the input array is not big enough for the found objects it returns
// kErrOutOfMem.
ErrorCode IniParse(Str ini_str, IniObj *objs, size_t n_objs, size_t *out_count);

// Writes an array of ini objects inside a writer, since the array may contain
// objects that are not in the correct order, we may want to use a O(n^2) pass
// to check all the objects that are in a given section.
// If you are sure that the objects are ordered in the following way:
// - section -> all the objects of that section -> another section -> ...
// you can pass true to the last parameter and the time complexity becomes O(n)
ErrorCode IniWrite(Writer *w, IniObj *objs, size_t n_objs, bool ordered);

#endif // IDIOM_INI_H
