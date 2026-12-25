#include <globaldefs.h>

struct FollowCamera_02037d88_12 {
    char unknown_0_[0x2c4];
    unsigned char zoomState_2c4_;
    unsigned char isZoomAllowed_2c5_;
};

// USA: StartFollowCameraZoomIn_020a2c70
extern "C" ARM int StartFollowCameraZoomIn_020a2c70(struct FollowCamera_02037d88_12* camera) {
    if (camera->isZoomAllowed_2c5_ != 0) {
        camera->zoomState_2c4_ = 1;
        return 1;
    }
    return 0;
}
