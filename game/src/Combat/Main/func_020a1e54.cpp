#include <globaldefs.h>

#if defined(jpn)
#define func_020a1e54 func_020a3bcc
#endif

extern "C" void LoadOverlay_020a1940(int);
extern volatile unsigned char gOverlayStacks_02109da4;
extern signed char data_02109dae[];
extern signed char gOverlayIds_020f1962[];

// USA: func_020a1e54
extern "C" ARM void func_020a1e54(int arg0) {
    if (gOverlayStacks_02109da4 == 0) return;
    gOverlayStacks_02109da4--;
    if (arg0 == 0 || gOverlayStacks_02109da4 == 0) return;
    signed char var0 = data_02109dae[gOverlayStacks_02109da4 - 1];
    LoadOverlay_020a1940(gOverlayIds_020f1962[var0]);
}
