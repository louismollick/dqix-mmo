#include <globaldefs.h>

extern "C" void* ResetCameraMotion_020a0d58(void*);

// USA: ResetCameraTargetMotion_0202ee94
extern "C" ARM void* ResetCameraTargetMotion_0202ee94(void* camera) {
    return ResetCameraMotion_020a0d58((char*)camera + 0x194);
}
