#include <globaldefs.h>

extern "C" void ResetCameraMotion_020a0d58(void* motion);
extern "C" void SetCameraOrbitFromArray_0202e694(void* camera, int* orbit);

// USA: RestoreSavedFollowCameraAngle_020a2744
extern "C" ARM void RestoreSavedFollowCameraAngle_020a2744(char* camera) {
    ResetCameraMotion_020a0d58(camera + 0x248);
    *(int*)(camera + 0x220) = *(short*)(camera + 0x21e);
    SetCameraOrbitFromArray_0202e694(camera, (int*)(camera + 0x220));
}
