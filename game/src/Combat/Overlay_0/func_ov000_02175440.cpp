#include <globaldefs.h>

struct TextWindowManager_0205d0e0_2 {
    char unknown_0_[0x98];
    int pBGLayers_98_;
    void* pTextWindows_9c_;
    char unknown_a0_[0x14];
    unsigned char textWindowCount_b4_;
};
extern "C" void* GetLastOpenedTextWindow_0205d888(struct TextWindowManager_0205d0e0_2* windowManager);
extern "C" int IsTextWindowReady_0204c7cc(unsigned char* textWindow);
extern "C" void SetMenuCursorTouchedIndex_0205bc24(void* cursor, int index);

// USA: ClearBattleMenuTouchedIndex_ov000_02175440
extern "C" ARM void ClearBattleMenuTouchedIndex_ov000_02175440(void* battleUI) {
    void* textWindow = GetLastOpenedTextWindow_0205d888((struct TextWindowManager_0205d0e0_2*)((char*)battleUI + 0x188));
    if (textWindow == 0) return;
    if (!IsTextWindowReady_0204c7cc((unsigned char*)textWindow)) return;
    if (((unsigned char*)textWindow)[0xc5] & 0x2) return;
    SetMenuCursorTouchedIndex_0205bc24((char*)battleUI + 0x18c, -1);
}
