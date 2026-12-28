#include <idiom/sorting.h>
#include <idiom/memory.h>

//============================================================================//
// Private helpers definition                                                 //
//============================================================================//

//============================================================================//
// Public interface implementation                                            //
//============================================================================//

ErrorCode Sort(void *buff, size_t n_items, size_t item_size, SortCmpFunc fn)
{
  if ((buff == NULL && n_items != 0) || item_size == 0 || fn == NULL) {
    return kErrInvalidParam;
  }

  return kErrNone;
}

//============================================================================//
// Private helpers implementation                                             //
//============================================================================//
