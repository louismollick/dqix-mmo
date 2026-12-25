#include <globaldefs.h>

extern char gSoundResourceMasks_0210f3c0;

// USA: func_020bbf18
extern "C" ARM void func_020bbf18(void) {
    *(int*)(&gSoundResourceMasks_0210f3c0 + 0x8) = 0;
    *(int*)(&gSoundResourceMasks_0210f3c0 + 0x0) = 0;
    *(int*)(&gSoundResourceMasks_0210f3c0 + 0x4) = 0;
}
