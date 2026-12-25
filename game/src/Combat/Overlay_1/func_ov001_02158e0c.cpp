#include <globaldefs.h>

extern "C" void* func_ov001_02158d8c(void** arg0);

// USA: AppendCameraOrbitCommand_ov001_02158e0c
extern "C" ARM void* AppendCameraOrbitCommand_ov001_02158e0c(void** cameraCommandPlayer) {
    unsigned int* command = (unsigned int*)func_ov001_02158d8c(cameraCommandPlayer);
    if (command == 0)
        return 0;
    unsigned int* lastCommand = (unsigned int*)cameraCommandPlayer[5];
    if (lastCommand != 0)
        lastCommand[0x12] = (unsigned int)command;
    cameraCommandPlayer[5] = command;
    command[0x12] = 0;
    if (cameraCommandPlayer[4] == 0)
        cameraCommandPlayer[4] = command;
    return command;
}
