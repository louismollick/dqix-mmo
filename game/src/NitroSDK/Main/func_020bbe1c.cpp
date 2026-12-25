#include <globaldefs.h>

extern "C" void func_020d1fb0(int arg0, int arg1);

struct Struct_0210f3c0 { unsigned int unknown_0_; unsigned int unknown_4_; unsigned int unknown_8_; };
extern Struct_0210f3c0 gSoundResourceMasks_0210f3c0;

// USA: func_020bbe1c
extern "C" ARM int func_020bbe1c(int arg0) {
    if (arg0 == 0) return 1;
    if (arg0 & gSoundResourceMasks_0210f3c0.unknown_8_) return 0;
    func_020d1fb0(arg0, 0);
    gSoundResourceMasks_0210f3c0.unknown_8_ |= arg0;
    return 1;
}
