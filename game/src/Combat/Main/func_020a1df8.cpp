#include <globaldefs.h>

#if defined(jpn)
#define func_020c9be0 func_020cb6ac
#endif

#if defined(jpn)
#define func_020a1df8 func_020a3b70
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
extern signed char gOverlayIds_020f1962[];

// USA: func_020a1df8
extern "C" ARM void func_020a1df8(int arg0) {
    if (gOverlayStacks_02109da4.overlayCount_0_ >= 8) func_020c9be0();
    if ((unsigned int)arg0 >= 7) return;
    LoadOverlay_020a1940(gOverlayIds_020f1962[arg0]);
    gOverlayStacks_02109da4.overlayEntries_a_[gOverlayStacks_02109da4.overlayCount_0_] = arg0;
    gOverlayStacks_02109da4.overlayCount_0_++;
}
