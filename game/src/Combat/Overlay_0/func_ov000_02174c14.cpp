#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov000_02174c14_7520 = 0x1f98, Enum_ov000_02174c14_7528 = 0x1fa0, Enum_ov000_02174c14_7538 = 0x1faa };
#else
enum { Enum_ov000_02174c14_7520 = 0x1d60, Enum_ov000_02174c14_7528 = 0x1d68, Enum_ov000_02174c14_7538 = 0x1d72 };
#endif
#include "std_library_functions.h"

struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(struct TextWindowManager_0205d6a0* windowManager, int isAll);
extern "C" int IsPanelMemberIncapacitated_ov000_021719f8(int* panel);
extern "C" void CloseTextWindow_0204c804(void* textWindow);

struct Struct_ov000_02174c14 {
    char unknown_0_[0xc];
    short currHP_c_;
    char unknown_e_[0x44 - 0xe];
    int x_44_;
    int y_48_;
    int memberIndex_4c_;
#if defined(jpn)
    char unknown_50_[0xc7 - 0x50];
#else
    char unknown1_50_[0x87 - 0x50];
#endif
    unsigned char isInParty_87_;
    char unknown_88_[0x448 - 0x88];
};

struct Struct_ov000_02174c14_2 {
    char unknown_0_[0xac];
    short tileX_ac_;
    short tileY_ae_;
    char unknown_b0_[0xc2 - 0xb0];
    short palette_c2_;
};

// USA: ResetToPartyCommandMenu_ov000_02174c14
extern "C" ARM void ResetToPartyCommandMenu_ov000_02174c14(char* battleUI) {
    struct Struct_ov000_02174c14* panel;
    int i;

    CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)(battleUI + 0x188), 1);
    memset(battleUI + Enum_ov000_02174c14_7520, 0, 8);
    *(signed char*)(battleUI + Enum_ov000_02174c14_7528) = 0;
    (battleUI + *(signed char*)(battleUI + Enum_ov000_02174c14_7528))[Enum_ov000_02174c14_7520] = 1;

    for (i = 0; i < 4; i++) {
        panel = (struct Struct_ov000_02174c14*)(battleUI + 0x958) + *(signed char*)(battleUI + 0x6c + i);
        if (panel->memberIndex_4c_ < 0) continue;
        if (panel->currHP_c_ == 0) continue;
        if (IsPanelMemberIncapacitated_ov000_021719f8((int*)panel)) continue;
        if (panel->isInParty_87_ == 0) continue;

        struct Struct_ov000_02174c14_2* textWindow = (struct Struct_ov000_02174c14_2*)(battleUI + 0x284);
        int panelX = panel->x_44_;
        int panelY = panel->y_48_;
        CloseTextWindow_0204c804(textWindow);
        textWindow->tileX_ac_ = (panelX >> 3) + 9;
        textWindow->tileY_ae_ = panelY >> 3;
        textWindow->palette_c2_ = 0;
        *(unsigned short*)(battleUI + Enum_ov000_02174c14_7538) |= 2;
        return;
    }
}
