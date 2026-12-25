#include <globaldefs.h>
#include "NitroSDK/Memory.h"
#include "NitroSDK/Cache.h"


// USA: func_020d84f8
extern "C" ARM unsigned int func_020d84f8(void* arg0, unsigned int arg1) {
    VectorizedMemset(arg0, 0, arg1);
    CleanInvalidateCacheRange((const void*)(arg0), arg1);
    return arg1;
}
