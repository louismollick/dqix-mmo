#include <globaldefs.h>
#include "Util/Random.h"

enum { Enum_ov000_02160ef8_668 = 0x29c };

// USA: func_ov000_02160ef8
extern "C" ARM struct Random* func_ov000_02160ef8(unsigned char* arg0) {
    return *(struct Random**)(arg0 + Enum_ov000_02160ef8_668);
}
