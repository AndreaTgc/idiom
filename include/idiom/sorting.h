#ifndef IDIOM_SORTING_H
#define IDIOM_SORTING_H

#include <idiom/basic.h>

// Any Sort call relies on a user define compare function that must follow this
// specification:
// - Returns 0 if the two items are equal
// - Returns < 0 if the first item has to be sorted before the second
// - Returns > 0 if the second item has to be sorted before the first 
typedef int (*SortCmpFunc)(const void *, const void *);

// A sort implementation for any type, it guarantees O(n * log(n)) for time
// complexity and does not perform any allocation during the sorting
// NOTE: This sort is not stable
ErrorCode Sort(void *buff, size_t n_items, size_t item_size, SortCmpFunc fn);

#endif // IDIOM_SORTING_H
