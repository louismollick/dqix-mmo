#include <globaldefs.h>

// USA: SetLoadingSlimeDisappearFrame_020dde98
extern "C" ARM void SetLoadingSlimeDisappearFrame_020dde98(void* slime, short frame) {
    *(short*)((char*)slime + 0x2) = frame;
}
