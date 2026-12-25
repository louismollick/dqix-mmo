#include <globaldefs.h>

// USA: SetFollowCameraRecentering_020a2cd8
extern "C" ARM void SetFollowCameraRecentering_020a2cd8(unsigned char* camera, int isRecentering) {
    if (isRecentering != 0) {
        camera[0x245] |= 2;
    } else {
        camera[0x245] &= ~2;
    }
}
