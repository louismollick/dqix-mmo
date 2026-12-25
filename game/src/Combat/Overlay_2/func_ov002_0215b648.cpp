#include <globaldefs.h>

struct TextWindowManager_0205d81c;
struct TextWindow_0205d0e0;

extern "C" struct TextWindow_0205d0e0* FindTextWindow_0205d81c(struct TextWindowManager_0205d81c* windowManager, int windowId);
extern "C" void RebuildMenuWindowText_ov002_0215b9a4(unsigned char* menu, int windowId, int hasCursorMark);
#if defined(jpn)
extern const unsigned char gPartyStatsChangeWindowIds_ov002_0216c984[6];
#else
extern const unsigned char gPartyStatsChangeWindowIds_ov002_0216c984[6];
#endif

// USA: RebuildWindowsOnPartyStatsChange_ov002_0215b648
#if defined(jpn)
extern "C" ARM void RebuildWindowsOnPartyStatsChange_ov002_0215b648(unsigned char* menu) {
    if (menu[0x1b88] == 0) {
        return;
    }
    int i;
    for (i = 0; i < 6; i++) {
        unsigned char windowId = gPartyStatsChangeWindowIds_ov002_0216c984[i];
        struct TextWindow_0205d0e0* window = FindTextWindow_0205d81c((struct TextWindowManager_0205d81c*)(menu + 0xe20), windowId);
        if (window == 0) {
            continue;
        }
        unsigned short palette = *(unsigned short*)((char*)window + 0xc2);
        int hasCursorMark = (palette != 0) ? 1 : 0;
        RebuildMenuWindowText_ov002_0215b9a4(menu, windowId, hasCursorMark);
    }
}
#else
extern "C" ARM void RebuildWindowsOnPartyStatsChange_ov002_0215b648(unsigned char* menu) {
    if (menu[0x1cc4] == 0) {
        return;
    }
    struct TextWindowManager_0205d81c* windowManager = (struct TextWindowManager_0205d81c*)(menu + 0x2c8 + 0xc00);
    int i;
    for (i = 0; i < 6; i++) {
        unsigned char windowId = gPartyStatsChangeWindowIds_ov002_0216c984[i];
        struct TextWindow_0205d0e0* window = FindTextWindow_0205d81c(windowManager, windowId);
        if (window == 0) {
            continue;
        }
        unsigned short palette = *(unsigned short*)((char*)window + 0xc2);
        int hasCursorMark = (palette != 0) ? 1 : 0;
        RebuildMenuWindowText_ov002_0215b9a4(menu, windowId, hasCursorMark);
    }
}
#endif
