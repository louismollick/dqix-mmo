#include <globaldefs.h>


enum { Enum_ov000_02160fd4_22004 = 0x55f4 };

// USA: func_ov000_02160fd4
extern "C" ARM int func_ov000_02160fd4(void* battleScene, int flags) {
    return *(int*)((char*)battleScene + Enum_ov000_02160fd4_22004) & flags;
}
