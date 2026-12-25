#include <globaldefs.h>

#if defined(jpn)
#define REGION_OFFSET_0 0x28
#define REGION_OFFSET_1 0x800
#else
#define REGION_OFFSET_0 0x5c
#define REGION_OFFSET_1 0x960
#endif

#include "std_library_functions.h"

extern "C" void ConfigurePanelMenuCursors_ov000_0217ab8c(void* panel, int panelCount, int enemyTargetCount);
extern "C" void func_ov000_02179a70(void* arg0, void* arg1, int arg2, void* arg3);
extern "C" int GetMessageWindow_020421a0(void);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

// USA: OpenPanelAllyTargetMenu_ov000_0217992c
extern "C" ARM void OpenPanelAllyTargetMenu_ov000_0217992c(char* battleUI, void* panel, int panelCount, int enemyTargetCount) {
    if (panel == NULL) return;

    int panelX = *(int*)((char*)panel + 0x44);
    int panelY = *(int*)((char*)panel + 0x48);
    ConfigurePanelMenuCursors_ov000_0217ab8c(panel, panelCount, enemyTargetCount);

    signed char allyTargetCount = *(signed char*)(battleUI + 0x78);
    char* windowManager = battleUI + 0x188;
    if (allyTargetCount == 3) {
#if defined(jpn)
        *(short*)(windowManager + 0xa0) = 0xa;
#else
        *(short*)(windowManager + 0xa0) = 0xc;
#endif
        *(short*)(windowManager + 0xa2) = 6;
    } else {
#if defined(jpn)
        *(short*)(windowManager + 0xa0) = 0xa;
#else
        *(short*)(windowManager + 0xa0) = 0xc;
#endif
        *(short*)(windowManager + 0xa2) = 1;
    }
#if defined(jpn)
    *(short*)(windowManager + 0xa4) = (panelX >> 3) + 0x16;
#else
    *(short*)(windowManager + 0xa4) = (panelX >> 3) + 0x14;
#endif
    *(short*)(windowManager + 0xa6) = (panelY >> 3);
    *(short*)(windowManager + 0xa8) = 0xc;
    *(short*)(windowManager + 0xaa) = 8;
    *(short*)(windowManager + 0xac) = 0xa;
    *(short*)(windowManager + 0xae) = 0xb;
    *(unsigned char*)(windowManager + 0xb1) = 0x12;

    int messageWindow = GetMessageWindow_020421a0();
    void* textBuffer = *(void**)((char*)messageWindow + REGION_OFFSET_0);
    memset(textBuffer, 0, REGION_OFFSET_1);
    func_ov000_02179a70(battleUI, panel, panelCount, textBuffer);
#if defined(jpn)
    OpenTextWindow_0205d304(windowManager, textBuffer, 0, 1, 0, 1, 0);
#else
    OpenTextWindow_0205d304(windowManager, textBuffer, 0, 1, 0, 1, 0, 0);
#endif
}
