#include <globaldefs.h>
#include "std_library_functions.h"
#include "Combat/Overlay_1/EventArgs.h"

extern "C" void* AppendCameraShakeCommand_ov001_02158e4c(void** cameraCommandPlayer);

// USA: func_ov001_021591d0
extern "C" ARM void func_ov001_021591d0(void** arg0, Struct_ov001_02158efc arg1, int arg2) {
    unsigned int* var0 = (unsigned int*)AppendCameraShakeCommand_ov001_02158e4c(arg0);
    if (var0 != 0) {
        var0[0] = 0x10;
        memcpy((char*)var0 + 0x4, &arg1, 0xc);
        var0[7] = arg2;
    }
}
