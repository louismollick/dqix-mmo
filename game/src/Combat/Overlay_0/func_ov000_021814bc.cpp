#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/StringList.h"

extern "C" int IsPanelMemberIncapacitated_ov000_021719f8(int* panel);
extern "C" void __clear(void* arg0, int arg1);
#if defined(jpn)
extern "C" int PickIncapacitatedPanelStatusText_ov000_02171a74(void* panel);
struct Struct_0201099c_3;
#else
extern "C" int PickIncapacitatedPanelStatusText_ov000_02171a74(void* panel, char* statusText);
#endif

struct Struct_0203c108_3;
extern "C" void SetSpriteText_0203c108(struct Struct_0203c108_3* spriteText, char* text);

struct Struct_ov000_021814bc {
    char unknown_0_[0x28];
    int statusFlags_28_;
    char unknown_2c_[0x3c - 0x2c];
    int savedStatusFlags_3c_;
    char unknown_40_[0x4c - 0x40];
    int memberIndex_4c_;
#if defined(jpn)
    char unknown_50_[0x488 - 0x50];
#else
    char unknown1_50_[0x448 - 0x50];
#endif
};

// USA: ShowIncapacitatedPanelStatusText_ov000_021814bc
extern "C" ARM void ShowIncapacitatedPanelStatusText_ov000_021814bc(char* battleUI) {
#if !defined(jpn)
    char text[0x80];
#endif
    struct Struct_ov000_021814bc* panel;
    int i;
    (void)GameState::GetInstance();
    for (i = 0; i < 4; i++) {
        panel = (struct Struct_ov000_021814bc*)(battleUI + 0x958) + *(signed char*)(battleUI + i + 0x6c);
        if (panel->memberIndex_4c_ < 0) continue;
        panel->savedStatusFlags_3c_ = panel->statusFlags_28_;
        if (!IsPanelMemberIncapacitated_ov000_021719f8((int*)panel)) continue;
#if defined(jpn)
        int statusStringIndex = PickIncapacitatedPanelStatusText_ov000_02171a74(panel);
        if (statusStringIndex < 0) continue;
        char* text = (char*)((int)((StringList*)((struct Struct_0201099c_3*)(battleUI + 0xb8)))->GetString(statusStringIndex));
#else
        __clear(text, 0x80);
        if (PickIncapacitatedPanelStatusText_ov000_02171a74(panel, text) < 0) continue;
#endif
        SetSpriteText_0203c108((struct Struct_0203c108_3*)((char*)panel + 0x50), text);
    }
}
