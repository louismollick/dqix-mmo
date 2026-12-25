#include <globaldefs.h>

// USA: SetFollowCameraHomeAngle_020a2788
extern "C" ARM void SetFollowCameraHomeAngle_020a2788(void* camera, short homeAngle) {
    *(short*)((char*)camera + 0x246) = homeAngle;
}
