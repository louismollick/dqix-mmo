#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" int GetMessageWindow_020421a0();
extern "C" void ConfigureBattleMenuCursors_ov000_0217c638(void* battleUI, int panelCount, int enemyTargetCount);
extern "C" void BuildTacticsMemberListText_ov000_021777e4(void* battleUI, void* buffer);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

struct Struct_ov000_0217768c {
    char unknown_0_[0x44];
    int x_44_;
    int y_48_;
};

// USA: OpenBattleTacticsMemberMenu_ov000_0217768c
extern "C" ARM void OpenBattleTacticsMemberMenu_ov000_0217768c(void* battleUI, struct Struct_ov000_0217768c* panel, int panelCount, int enemyTargetCount) {
    char* battleUIView = (char*)battleUI;
    if (panel == 0) {
        return;
    }
    int panelX = panel->x_44_;
    int panelY = panel->y_48_;
    ConfigureBattleMenuCursors_ov000_0217c638(battleUIView, panelCount, enemyTargetCount);
    char* windowManager = battleUIView + 0x188;
    *(short*)(windowManager + 0xa0) = 0x15;
    *(short*)(windowManager + 0xa2) = 1;
    *(short*)(windowManager + 0xa4) = (panelX >> 3) + 9;
    *(short*)(windowManager + 0xa6) = (panelY >> 3) + 1;
    *(short*)(windowManager + 0xac) = 0xa;
    *(short*)(windowManager + 0xae) = 0xd;
    if (panelCount == 2) {
        *(short*)(windowManager + 0xa8) = 0xc;
        *(short*)(windowManager + 0xaa) = 0xa;
    }
    if (panelCount == 3) {
        *(short*)(windowManager + 0xa8) = 0xc;
        *(short*)(windowManager + 0xaa) = 8;
    }
    if (panelCount == 4) {
        *(short*)(windowManager + 0xac) = 0xa;
        *(short*)(windowManager + 0xae) = 0xb;
        *(short*)(windowManager + 0xa8) = 0xc;
        *(short*)(windowManager + 0xaa) = 4;
    }
    *(unsigned char*)(windowManager + 0xb1) = 3;
#if defined(jpn)
    void* text = *(void**)((char*)GetMessageWindow_020421a0() + 0x28);
#else
    void* text = *(void**)((char*)GetMessageWindow_020421a0() + 0x5c);
#endif
#if defined(jpn)
    memset(text, 0, 0x800);
#else
    memset(text, 0, 0x960);
#endif
    BuildTacticsMemberListText_ov000_021777e4(battleUIView, text);
#if defined(jpn)
    OpenTextWindow_0205d304(windowManager, text, 0, 1, 0, 1, 0);
#else
    OpenTextWindow_0205d304(windowManager, text, 0, 1, 0, 1, 0, 0);
#endif
}
