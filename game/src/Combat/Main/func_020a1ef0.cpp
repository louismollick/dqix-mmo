#include <globaldefs.h>

#if defined(jpn)
#define func_020c9be0 func_020cb6ac
#endif


extern "C" void func_020c9be0(void);
extern "C" void LoadOverlay_020a1940(int);
struct OverlayStacks_02109da4 {
    unsigned char overlayCount_0_;
    unsigned char subOverlayCount_1_;
    signed char subOverlayEntries_2_[8];
    signed char overlayEntries_a_[8];
};
extern OverlayStacks_02109da4 gOverlayStacks_02109da4;
extern signed char gSubOverlayIds_020f1977[];

// USA: PushSubOverlay_020a1ef0
extern "C" ARM void PushSubOverlay_020a1ef0(int subOverlayEntry) {
    if (gOverlayStacks_02109da4.subOverlayCount_1_ >= 8) func_020c9be0();
    if ((unsigned int)subOverlayEntry >= 7) return;
    LoadOverlay_020a1940(gSubOverlayIds_020f1977[subOverlayEntry]);
    gOverlayStacks_02109da4.subOverlayEntries_2_[gOverlayStacks_02109da4.subOverlayCount_1_] = subOverlayEntry;
    gOverlayStacks_02109da4.subOverlayCount_1_++;
}
