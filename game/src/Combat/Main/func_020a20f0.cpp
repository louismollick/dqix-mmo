#include <globaldefs.h>
extern "C" int GetKeyControlledCameraMode_020a3570(struct Struct_0204a170*);

extern "C" void UpdateFollowCameraOrbit_020a212c(void* camera, int isTurnInputRead);

// USA: func_020a20f0
extern "C" ARM void func_020a20f0(void* arg0) {
    unsigned char* var0 = (unsigned char*)arg0;
    if (GetKeyControlledCameraMode_020a3570((struct Struct_0204a170*)(arg0))) {
        var0[0x244] |= 8;
        return;
    }
    if (*(int*)(var0 + 0x238) == 0) {
        return;
    }
    UpdateFollowCameraOrbit_020a212c(arg0, 1);
}
