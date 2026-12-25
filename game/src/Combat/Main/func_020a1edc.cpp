#include <globaldefs.h>

extern unsigned char gOverlayStacks_02109da4[];

// USA: ClearSubOverlayStack_020a1edc
extern "C" ARM void ClearSubOverlayStack_020a1edc() {
    gOverlayStacks_02109da4[1] = 0;
}
