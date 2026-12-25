#include <globaldefs.h>
#include "NitroSDK/Memory.h"
#include "NitroSDK/Cache.h"


// USA: func_020d8524
extern "C" ARM unsigned int func_020d8524(void* arg0, const void* arg1, unsigned int arg2) {
    VectorizedInvertedMemcpy(arg1, arg0, arg2);
    CleanInvalidateCacheRange((const void*)(arg0), arg2);
    return arg2;
}
