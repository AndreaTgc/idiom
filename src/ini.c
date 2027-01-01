#include <idiom/ini.h>
#include <idiom/format.h>

//============================================================================//
// Private helpers definition                                                 //
//============================================================================//

static ErrorCode IniWriteForSection(Writer *w, IniObj *objs, size_t n_objs,
    size_t sect_index);

//============================================================================//
// Public interface implementation                                            //
//============================================================================//

ErrorCode IniParse(Str ini_str, IniObj *objs, size_t n_objs, size_t *out_count)
{
  if (ini_str.data == NULL && ini_str.size != 0) { return kErrInvalidParam; }
  if (objs == NULL && n_objs != 0) { return kErrInvalidParam; }
  if (out_count == NULL) { return kErrInvalidParam; }

  size_t current_section = SIZE_MAX;
  *out_count = 0;

  while (ini_str.size > 0 && *out_count < n_objs) {
    Str line = StrTrim(StrCut(&ini_str, '\n'));
    if (line.size == 0) { continue; }
    if (line.data[0] == '#' || line.data[0] == ';') { continue; }
    
    if (line.data[0] == '[') {
      if (line.size < 3) { return kErrCannotParse; }
      if (line.data[line.size - 1] != ']') { return kErrCannotParse; }
      Str s = (Str) { line.data + 1, line.size - 2 };
      s = StrTrim(s);
      if (s.size == 0) { return kErrCannotParse; }
      current_section = *out_count;
      objs[(*out_count)++] = (IniObj) { .type = kIniSection, .as.section = s };
      continue;
    }

    // In the format that we parse we always want a section before the keys.
    if (current_section == SIZE_MAX) { return kErrCannotParse; }

    Str key = StrTrim(StrCut(&line, '='));
    Str val = StrTrim(line);
    if (key.size == 0 || val.size == 0) { return kErrCannotParse; }
    objs[(*out_count)++] = (IniObj) {
      .type = kIniPair,
      .as.pair.key = key,
      .as.pair.value = val,
      .as.pair.sect_id = current_section
    };
  }

  // If we still have stuff inside the string that means that the array wasn't
  // big enough to store the entire file
  return ini_str.size > 0 ? kErrOutOfMemory : kErrNone;
}

ErrorCode IniWrite(Writer *w, IniObj *objs, size_t n_objs, bool ordered)
{
  if (w == NULL || (objs == NULL && n_objs)) { return kErrInvalidParam; } 

  for (size_t i = 0; i < n_objs && w->error == kErrNone; i++) {
    if (objs[i].type == kIniSection) {
      FMT_WRITE(w, "[{}]\n", FmtMakeStr(objs[i].as.section));
      if (!ordered) {
        ErrorCode err = IniWriteForSection(w, objs, n_objs, i);
        if (err != kErrNone) { return err; }
      }
    } else if (ordered) {
      FMT_WRITE(w, "{}={}\n", FmtMakeStr(objs[i].as.pair.key),
          FmtMakeStr(objs[i].as.pair.value));
    }
  }

  return w->error;
}

//============================================================================//
// Private helpers implementation                                             //
//============================================================================//

static ErrorCode IniWriteForSection(Writer *w, IniObj *objs, size_t n_objs,
    size_t sect_index)
{
  for (size_t i = 0; i < n_objs; i++) {
    if (objs[i].type == kIniPair && objs[i].as.pair.sect_id == sect_index) {
      FMT_WRITE(w, "{}={}\n", FmtMakeStr(objs[i].as.pair.key),
          FmtMakeStr(objs[i].as.pair.value));
      if (w->error != kErrNone) { return w->error; }
    }
  }
  return kErrNone;
}
