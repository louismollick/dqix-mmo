#include <globaldefs.h>

// USA: IsFollowCameraRecentering_020a2cc4
extern "C" ARM int IsFollowCameraRecentering_020a2cc4(unsigned char* camera) {
    return (camera[0x245] & 2) != 0;
}
