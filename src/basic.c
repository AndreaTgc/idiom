#include <idiom/basic.h>

//============================================================================//
// Public interface implementation                                            //
//============================================================================//

const char *const ErrorCodeNames[kErrorCodeCount] = {
#define XMACRO_ERRORCODE_GENERATE_ARRAY_ENTRY(x) [kErr##x] = #x,
  XMACRO_ERRORCODE_LIST(XMACRO_ERRORCODE_GENERATE_ARRAY_ENTRY)
#undef XMACRO_ERRORCODE_GENERATE_ARRAY_ENTRY 
};
