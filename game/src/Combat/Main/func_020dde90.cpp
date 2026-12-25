#include <globaldefs.h>

// USA: SetLoadingSlimeAppearFrame_020dde90
extern "C" ARM void SetLoadingSlimeAppearFrame_020dde90(void* slime, short frame) {
    *(short*)((char*)slime + 0x0) = frame;
}
