#include <globaldefs.h>

extern unsigned char gOverlayStacks_02109da4[];

// USA: ClearOverlayStack_020a1de4
extern "C" ARM void ClearOverlayStack_020a1de4() {
    gOverlayStacks_02109da4[0] = 0;
}
