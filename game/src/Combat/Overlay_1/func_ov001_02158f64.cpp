#include <globaldefs.h>
#include "std_library_functions.h"
#include "Combat/Overlay_1/EventArgs.h"

extern "C" void* AppendCameraViewCommand_ov001_02158dcc(void*);

// USA: QueueCameraMoveCommand_ov001_02158f64
extern "C" ARM void QueueCameraMoveCommand_ov001_02158f64(void* cameraCommandPlayer, Struct_ov001_02158efc eye, Struct_ov001_02158efc target, int duration, int isEyePlacedByOrbit, unsigned char isSnappedToEnd) {
    char* command = (char*)AppendCameraViewCommand_ov001_02158dcc(cameraCommandPlayer);
    if (command != NULL) {
        *(int*)command = 3;
        memcpy(command + 4, &eye, 0xc);
        memcpy(command + 0x10, &target, 0xc);
        *(int*)(command + 0x1c) = duration;
        *(int*)(command + 0x20) = isEyePlacedByOrbit;
        *(int*)(command + 0x24) = isSnappedToEnd;
    }
}
