#include <globaldefs.h>

extern "C" void* ResetCameraMotion_020a0d58(void*);

// USA: ResetCameraEyeMotion_0202ee84
extern "C" ARM void* ResetCameraEyeMotion_0202ee84(char* camera) {
    return ResetCameraMotion_020a0d58(camera + 0x16c);
}
