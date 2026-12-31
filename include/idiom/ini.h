#ifndef IDIOM_INI_H
#define IDIOM_INI_H

#include <idiom/basic.h>
#include <idiom/io.h>
#include <idiom/strings.h>

typedef enum IniObjType { kIniSection = 0, kIniPair = 1 } IniObjType;

typedef struct IniObj {
  IniObjType type;
  union {
    Str section;
    struct {
      Str key, value;
      size_t sect_id;
    } pair;
  } as;
} IniObj;

// Parses an ini string and puts the parsed objects into the objs array up to
// n_objs. If the ini syntax is not correct it returns kErrCannotParse and if
// the input array is not big enough for the found objects it returns
// kErrOutOfMem.
ErrorCode IniParse(Str ini_str, IniObj *objs, size_t n_objs, size_t *out_count);

ErrorCode IniWrite(Writer *w, IniObj *objs, size_t n_objs);

#endif // IDIOM_INI_H
