#include <globaldefs.h>

extern "C" void* func_ov001_02158d8c(void** arg0);

// USA: AppendCameraShakeCommand_ov001_02158e4c
extern "C" ARM void* AppendCameraShakeCommand_ov001_02158e4c(void** cameraCommandPlayer) {
    unsigned int* command = (unsigned int*)func_ov001_02158d8c(cameraCommandPlayer);
    if (command == 0)
        return 0;
    unsigned int* lastCommand = (unsigned int*)cameraCommandPlayer[9];
    if (lastCommand != 0)
        lastCommand[0x12] = (unsigned int)command;
    cameraCommandPlayer[9] = command;
    command[0x12] = 0;
    if (cameraCommandPlayer[8] == 0)
        cameraCommandPlayer[8] = command;
    return command;
}
