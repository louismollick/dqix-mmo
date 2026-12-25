#include <globaldefs.h>

struct Struct_0205d67c {
    char unknown_0_[0x98];
    int pBGLayers_98_;
    int pTextWindows_9c_;
    char unknown_a0_[0x14];
    unsigned char textWindowCount_b4_;
};

// USA: GetOpenTextWindowCount_0205d67c
extern "C" ARM int GetOpenTextWindowCount_0205d67c(struct Struct_0205d67c* windowManager) {
    if (windowManager->pBGLayers_98_ == 0) return 0;
    return windowManager->pTextWindows_9c_ != 0 ? windowManager->textWindowCount_b4_ : 0;
}
