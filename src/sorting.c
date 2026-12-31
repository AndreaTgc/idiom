#include <idiom/sorting.h>

//============================================================================//
// Private helpers definition                                                 //
//============================================================================//

// swaps two elements by copying the bytes over, requires minimal allocation so
// should be safe even for devices with very limited stack
static void SortSwapPair(unsigned char *a, unsigned char *b, size_t size);

// Gets the pointer of the element at a given index
static void *SortGetAt(void *base, size_t index, size_t item_size);

// Moves the items around following the heap based method
static void SortSiftDown(void *base, size_t root, size_t n_items,
    size_t item_size, SortCmpFunc fn);

//============================================================================//
// Public interface implementation                                            //
//============================================================================//

ErrorCode Sort(void *buff, size_t n_items, size_t item_size, SortCmpFunc fn)
{
  if ((buff == NULL && n_items != 0) || item_size == 0 || fn == NULL) {
    return kErrInvalidParam;
  }
  unsigned char *base = (unsigned char *)buff;
  
  // Build a max heap
  for (size_t i = n_items / 2; i > 0; i--) {
    SortSiftDown(base, i - 1, n_items, item_size, fn);
  }
  
  // The first item is always the biggest one left, move it to the end and
  // restore the heap on the remaining items
  for (size_t end = n_items; end > 1; end--) {
    SortSwapPair(base, SortGetAt(base, end - 1, item_size), item_size);
    SortSiftDown(base, 0, end - 1, item_size, fn);
  }
  
  return kErrNone;
}

//============================================================================//
// Private helpers implementation                                             //
//============================================================================//

static void SortSwapPair(unsigned char *a, unsigned char *b, size_t size)
{
  ASSERT(a != NULL && b != NULL && size != 0);
  for (size_t i = 0; i < size; i++) {
    unsigned char temp = a[i];
    a[i] = b[i];
    b[i] = temp;
  }
}

static void *SortGetAt(void *base, size_t index, size_t item_size)
{
  ASSERT(base != NULL && item_size != 0);
  return &((unsigned char *)base)[index * item_size];
}


static void SortSiftDown(void *base, size_t root, size_t n_items,
    size_t item_size, SortCmpFunc fn)
{
  ASSERT(base != NULL && item_size != 0 && fn != NULL);
  while (root < n_items / 2) {
    size_t child = 2 * root + 1;
    if (child + 1 < n_items &&
        fn(SortGetAt(base, child, item_size),
           SortGetAt(base, child + 1, item_size)) < 0) {
      child++;
    }

    void *parent_ptr = SortGetAt(base, root, item_size);
    void *child_ptr = SortGetAt(base, child, item_size);
    if (fn(parent_ptr, child_ptr) >= 0) { return; }

    SortSwapPair(parent_ptr, child_ptr, item_size);
    root = child;
  }
}
