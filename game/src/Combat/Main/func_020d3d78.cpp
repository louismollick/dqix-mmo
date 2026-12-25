#include <globaldefs.h>

// USA: func_020d3d78
extern "C" ARM void* func_020d3d78(unsigned char* arg0, int arg1) {
    if (arg1 < *(int*)(arg0 + 0xb4)) {
        return arg0 + arg1 * 0x24;
    }
    return NULL;
}
