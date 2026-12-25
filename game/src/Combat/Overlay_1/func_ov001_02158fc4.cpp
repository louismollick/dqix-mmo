#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void* AppendCameraViewCommand_ov001_02158dcc(void** cameraCommandPlayer);

// USA: func_ov001_02158fc4
extern "C" ARM void func_ov001_02158fc4(void** arg0, int arg1, int arg2, int arg3, int arg4) {
    unsigned int* var0 = (unsigned int*)AppendCameraViewCommand_ov001_02158dcc(arg0);
    if (var0 != 0) {
        var0[0] = 4;
        memcpy((char*)var0 + 0x10, &arg1, 0xc);
        var0[7] = arg4;
    }
}
