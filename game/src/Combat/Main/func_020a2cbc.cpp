#include <globaldefs.h>

struct FollowCamera_020a2cbc {
    char unknown_0_[0x2c5];
    unsigned char isZoomAllowed_2c5_;
};

// USA: SetFollowCameraZoomAllowed_020a2cbc
extern "C" ARM void SetFollowCameraZoomAllowed_020a2cbc(FollowCamera_020a2cbc* camera, int isZoomAllowed) {
    camera->isZoomAllowed_2c5_ = isZoomAllowed;
}
