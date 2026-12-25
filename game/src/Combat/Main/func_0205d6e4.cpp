#include <globaldefs.h>

extern "C" void CloseTextWindow_0204c804(void* textWindow);

struct Struct_0205d6e4_2 {
    char unknown_0_[0x98];
    int pBGLayers_98_;
    int pTextWindows_9c_;
    char unknown_a0_[0xb0 - 0xa0];
    unsigned char cursorWindowId_b0_;
    char unknown_b1_[0xb4 - 0xb1];
    unsigned char textWindowCount_b4_;
};

struct Struct_0205d6e4 {
    char unknown_0_[0xc2];
    unsigned short palette_c2_;
    unsigned char id_c4_;
};

// USA: CloseTopTextWindows_0205d6e4
extern "C" ARM void CloseTopTextWindows_0205d6e4(Struct_0205d6e4_2* windowManager, unsigned int count) {
    unsigned char i;

    if (windowManager->pBGLayers_98_ == 0) return;
    if (windowManager->pTextWindows_9c_ == 0) return;
    if (windowManager->textWindowCount_b4_ == 0) return;

    for (i = 0; i < count; i++) {
        int topIndex = windowManager->textWindowCount_b4_ - 1;
        void* textWindows = (void*)windowManager->pTextWindows_9c_;
        Struct_0205d6e4* topWindow = (Struct_0205d6e4*)((char*)textWindows + topIndex * 0xe0);
        topWindow->palette_c2_ = 0;
        topWindow->id_c4_ = 0;
        CloseTextWindow_0204c804(topWindow);

        int newCount = windowManager->textWindowCount_b4_ - 1;
        windowManager->textWindowCount_b4_ = newCount;
        int remainingCount = newCount & 0xff;
        if (remainingCount == 0) return;

        void* textWindowsForNewTop = (void*)windowManager->pTextWindows_9c_;
        int newTopIndex = remainingCount - 1;
        Struct_0205d6e4* newTopWindow = (Struct_0205d6e4*)((char*)textWindowsForNewTop + newTopIndex * 0xe0);
        newTopWindow->palette_c2_ = 0;

        int cursorWindowIndex = windowManager->textWindowCount_b4_ - 1;
        void* textWindowsForCursor = (void*)windowManager->pTextWindows_9c_;
        Struct_0205d6e4* cursorWindow = (Struct_0205d6e4*)((char*)textWindowsForCursor + cursorWindowIndex * 0xe0);
        windowManager->cursorWindowId_b0_ = cursorWindow->id_c4_;
    }
}
