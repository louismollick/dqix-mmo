#include <globaldefs.h>

extern "C" int IsCameraMotionActive_020a10a8(int*);

// USA: IsAnyCameraMotionActive_0202eeb4
extern "C" ARM int IsAnyCameraMotionActive_0202eeb4(char* camera) {
    int isActive = 1;
    int isEyeOrTargetActive = 1;
    if (IsCameraMotionActive_020a10a8((int*)(camera + 0x16c)) == 0) {
        if (IsCameraMotionActive_020a10a8((int*)(camera + 0x194)) == 0) isEyeOrTargetActive = 0;
    }
    if (isEyeOrTargetActive == 0) {
        if (IsCameraMotionActive_020a10a8((int*)(camera + 0x1bc)) == 0) isActive = 0;
    }
    return isActive;
}
