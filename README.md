# Idiom - a freestanding base layer for C projects


## Modules

The idiom library currently ships the following "modules":
- basic: the only place that includes standard headers and defines some base
  types that are used all around the project
- format: a custom formatting system for strings that doesn't rely on stdio.h
  and can include additional features
- strings: a module that contains basic char handling utilities to replace the
  ctype.h ones, string views and cstring functions
- io: a module that contains interfaces for reader and writers that can be used
  to abstract away the platform layer and write portable code at the application
  layer
- memory: basic memory operations that replace some of the ones found in the
  string.h header and more utilities like the arena allocator
- mathematics: checked math operations for integers and addidional math stuff
- bits: bit level utilities to write more readable code instead of concatenating
  bit operators directly into your code (provides portable replacements for GCC
  and clang's clz, ctz etc)
- random: pseudo random number generators
