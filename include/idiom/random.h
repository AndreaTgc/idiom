#ifndef IDIOM_RANDOM_H
#define IDIOM_RANDOM_H

#include <idiom/basic.h>

typedef struct PrngState {
  uint32_t state[4];
} PrngState;

uint32_t RandU32(PrngState *rstate);

#endif // IDIOM_RANDOM_H
