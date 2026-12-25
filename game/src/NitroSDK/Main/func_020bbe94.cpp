#include <globaldefs.h>

extern int gSoundResourceMasks_0210f3c0;

// USA: func_020bbe94
extern "C" ARM void func_020bbe94(int arg0) {
    gSoundResourceMasks_0210f3c0 &= ~arg0;
}
