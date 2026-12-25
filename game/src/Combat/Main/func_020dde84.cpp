#include <globaldefs.h>

// USA: SetLoadingSlimePosition_020dde84
extern "C" ARM void SetLoadingSlimePosition_020dde84(char* slime, int x, int y) {
    *(int*)(slime + 0x8) = x;
    *(int*)(slime + 0xc) = y;
}
