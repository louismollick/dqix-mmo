#include <globaldefs.h>

extern "C" void* ResetCameraMotion_020a0d58(void*);

// USA: ResetCameraOrbitMotion_0202eea4
extern "C" ARM void* ResetCameraOrbitMotion_0202eea4(void* camera) {
    return ResetCameraMotion_020a0d58((char*)camera + 0x1bc);
}
