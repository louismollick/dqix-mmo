#include <globaldefs.h>

#if defined(jpn)
#define REGION_OFFSET_0 0x28
#define REGION_OFFSET_1 0x800
#else
#define REGION_OFFSET_0 0x5c
#define REGION_OFFSET_1 0x960
#endif

#include "std_library_functions.h"

extern "C" int GetMessageWindow_020421a0();

extern "C" void ConfigureBattleMenuCursors_ov000_0217c638(void* battleUI, int panelCount, int enemyTargetCount);
extern "C" void BuildPartyMemberWeaponListText_ov000_02177d04(void* battleUI, void* buffer);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

struct Struct_ov000_02177bf0 {
    char unknown_0_[0x44];
    int x_44_;
    int y_48_;
};

// USA: OpenBattlePartyMemberWeaponMenu_ov000_02177bf0
extern "C" ARM void OpenBattlePartyMemberWeaponMenu_ov000_02177bf0(void* battleUI, struct Struct_ov000_02177bf0* panel, int panelCount, int enemyTargetCount) {
    char* battleUIView = (char*)battleUI;
    if (panel == 0) {
        return;
    }
    int panelX = panel->x_44_;
    int panelY = panel->y_48_;
    ConfigureBattleMenuCursors_ov000_0217c638(battleUIView, panelCount, enemyTargetCount);
    char* windowManager = battleUIView + 0x188;
    *(short*)(windowManager + 0xa0) = 0x15;
    *(short*)(windowManager + 0xa2) = 7;
    *(short*)(windowManager + 0xa4) = (panelX >> 3) + 9;
    *(short*)(windowManager + 0xa6) = (panelY >> 3) + 1;
    *(short*)(windowManager + 0xa8) = 0xc;
    *(short*)(windowManager + 0xaa) = 5;
    *(short*)(windowManager + 0xac) = 0xa;
    *(short*)(windowManager + 0xae) = 0xc;
    *(unsigned char*)(windowManager + 0xb1) = 5;
    void* text = *(void**)((char*)GetMessageWindow_020421a0() + REGION_OFFSET_0);
    memset(text, 0, REGION_OFFSET_1);
    BuildPartyMemberWeaponListText_ov000_02177d04(battleUIView, text);
#if defined(jpn)
    OpenTextWindow_0205d304(battleUIView + 0x188, text, 0, 0, 0, 1, 0);
#else
    OpenTextWindow_0205d304(battleUIView + 0x188, text, 0, 0, 0, 1, 0, 0);
#endif
}
