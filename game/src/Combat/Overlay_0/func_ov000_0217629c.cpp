#include <globaldefs.h>

struct TextWindowManager_0205d0e0_2 {
    char unknown_0_[0x98];
    int pBGLayers_98_;
    void* pTextWindows_9c_;
    char unknown_a0_[0x14];
    unsigned char textWindowCount_b4_;
};
extern "C" void* GetLastOpenedTextWindow_0205d888(struct TextWindowManager_0205d0e0_2* windowManager);

struct TextWindowManager_0205d6a0 {
    char unknown_0_[0x98];
    int unknown_98_;
    int unknown_9c_;
    char unknown_a0_[0xb3 - 0xa0];
    unsigned char textWindowCapacity_b3_;
};
extern "C" void CloseTextWindows_0205d6a0(struct TextWindowManager_0205d6a0* windowManager, int isAll);

struct TextWindow_0205d0e0 {
    char unknown_0_[0xC4];
    unsigned char unknown_c4_;
    char unknown_c5_[0xE0 - 0xC5];
};
struct TextWindowManager_0205d81c {
    char unknown_0_[0x98];
    int unknown_98_;
    struct TextWindow_0205d0e0* pTextWindows_9c_;
    char unknown_a0_[0xB3 - 0xA0];
    unsigned char textWindowCapacity_b3_;
    unsigned char unknown_b4_;
};
extern "C" struct TextWindow_0205d0e0* FindTextWindow_0205d81c(struct TextWindowManager_0205d81c* windowManager, int windowId);

extern unsigned char gPanelMenuAttachedWindowPairs_ov000_021834cc[8];
extern unsigned char data_ov000_021834cd[8];

// USA: ClosePanelMenuWindow_ov000_0217629c
extern "C" ARM void ClosePanelMenuWindow_ov000_0217629c(void* panel) {
    if (*(void**)((char*)panel + 0x38) == 0) return;
    int closeCount = 1;
    void* lastWindow = GetLastOpenedTextWindow_0205d888((struct TextWindowManager_0205d0e0_2*)*(void**)((char*)panel + 0x38));
    int i;
    for (i = 0; i < 4; i++) {
        if (gPanelMenuAttachedWindowPairs_ov000_021834cc[i << 1] == ((struct TextWindow_0205d0e0*)lastWindow)->unknown_c4_) {
            closeCount = 2;
            break;
        }
    }
    int j;
    for (j = 0; j < closeCount; j++) {
        CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)*(void**)((char*)panel + 0x38), 0);
    }
    lastWindow = GetLastOpenedTextWindow_0205d888((struct TextWindowManager_0205d0e0_2*)*(void**)((char*)panel + 0x38));
    if (lastWindow == 0) return;
    for (i = 0; i < 4; i++) {
        if (gPanelMenuAttachedWindowPairs_ov000_021834cc[i << 1] == ((struct TextWindow_0205d0e0*)lastWindow)->unknown_c4_) {
            int attachedWindowId = data_ov000_021834cd[i << 1];
            struct TextWindow_0205d0e0* attachedWindow = FindTextWindow_0205d81c((struct TextWindowManager_0205d81c*)*(void**)((char*)panel + 0x38), attachedWindowId);
            if (attachedWindow != 0) {
                *(short*)((char*)attachedWindow + 0xc2) = 0;
            }
            return;
        }
    }
}
