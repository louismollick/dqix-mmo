#include <globaldefs.h>

// USA: IsCameraMotionActive_020a10a8
extern "C" ARM int IsCameraMotionActive_020a10a8(int* motion) {
    return motion[0] != 0;
}
