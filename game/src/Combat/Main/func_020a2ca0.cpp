#include <globaldefs.h>

// USA: ResetFollowCameraZoom_020a2ca0
extern "C" ARM void ResetFollowCameraZoom_020a2ca0(unsigned char* camera) {
    camera[0x2c4] = 0;
    *(unsigned short*)(camera + 0x2c6) = 0;
    camera[0x2c5] = 1;
}
