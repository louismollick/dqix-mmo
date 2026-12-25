#include <globaldefs.h>

// USA: StartFollowCameraZoomOut_020a2c8c
extern "C" ARM void StartFollowCameraZoomOut_020a2c8c(unsigned char* camera) {
    if (camera[0x2c5] != 0) {
        camera[0x2c4] = 2;
    }
}
