#include <globaldefs.h>
#include "std_library_functions.h"

// USA: InitActionRunner_ov024_021eb510
extern "C" ARM void InitActionRunner_ov024_021eb510(void* actionRunner) {
    unsigned char* actionRunnerBytes = (unsigned char*)actionRunner;
    *(int*)(actionRunnerBytes+0x10) = 0;
    *(unsigned char*)(actionRunnerBytes+0x6c) = 0;
    *(int*)(actionRunnerBytes+0x14) = 0;
    *(short*)(actionRunnerBytes+0x44) = -1;
    *(int*)(actionRunnerBytes+0x18) = 0;
    *(int*)(actionRunnerBytes+0x4) = 0;
    *(int*)(actionRunnerBytes+0x8) = 0;
    *(int*)(actionRunnerBytes+0xc) = 0;
    *(unsigned char*)(actionRunnerBytes+0x6e) = 0;
    *(unsigned char*)(actionRunnerBytes+0x6f) = 1;
    *(float*)(actionRunnerBytes+0x1c) = 1.0f;
    *(unsigned char*)(actionRunnerBytes+0x71) = 0;
    *(unsigned char*)(actionRunnerBytes+0x72) = 0;
    *(unsigned char*)(actionRunnerBytes+0x73) = 0;
    *(unsigned char*)(actionRunnerBytes+0x47) = 0;
    *(unsigned char*)(actionRunnerBytes+0x76) = 0;
    *(unsigned char*)(actionRunnerBytes+0x78) = 0;
    *(unsigned char*)(actionRunnerBytes+0x79) = 0;
    *(unsigned char*)(actionRunnerBytes+0x77) = 0;
    *(unsigned char*)(actionRunnerBytes+0x7a) = 0;
    memset(actionRunnerBytes+0x48, 0, 0x20);
    *(int*)(actionRunnerBytes+0x68) = 0;
    memset(actionRunnerBytes+0x20, -1, 8);
    memset(actionRunnerBytes+0x28, -1, 0x10);
    memset(actionRunnerBytes+0x38, 0, 4);
    memset(actionRunnerBytes+0x3c, 0, 8);
}
