#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov000_0218048c_7538 = 0x1faa };
#else
enum { Enum_ov000_0218048c_7538 = 0x1d72 };
#endif

struct TextWindowManager_0205d1e0;
struct TextWindowManager_0205d274;
struct TextWindowManager_0205d2bc;
struct TextWindowManager_0205d6a0;

extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(struct TextWindowManager_0205d1e0*);
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(struct TextWindowManager_0205d274*);
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(struct TextWindowManager_0205d2bc*);
extern "C" void CloseTextWindows_0205d6a0(struct TextWindowManager_0205d6a0*, int);
extern "C" void PositionPartyMemberPanels_ov000_02174b14(void* battleUI);

struct Struct_ov000_0218048c {
    char unknown_0_[0x24];
    unsigned char flags_24_;
    char unknown_25_[0x4c - 0x25];
    int memberIndex_4c_;
#if defined(jpn)
    char unknown_50_[0x488 - 0x50];
#else
    char unknown1_50_[0x448 - 0x50];
#endif
};

// USA: ResetBattleCommandWindows_ov000_0218048c
extern "C" ARM void ResetBattleCommandWindows_ov000_0218048c(char* battleUI) {
    int i;
    ClearTextWindowManagerBGScreenData_0205d1e0((struct TextWindowManager_0205d1e0*)(battleUI + 0x188));
    FlushTextWindowManagerBGScreenData_0205d274((struct TextWindowManager_0205d274*)(battleUI + 0x188));
    CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((struct TextWindowManager_0205d2bc*)(battleUI + 0x188));
    CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)(battleUI + 0x188), 1);
    for (i = 0; i < 4; i++) {
        signed char panelIndex = *(signed char*)(battleUI + i + 0x6c);
        struct Struct_ov000_0218048c* panel = (struct Struct_ov000_0218048c*)(battleUI + 0x958) + panelIndex;
        if (panel->flags_24_ & 0x2) {
            panel->flags_24_ |= 0x4;
            *(int*)(battleUI + 0x17c) = panel->memberIndex_4c_;
        }
    }
    *(unsigned short*)(battleUI + Enum_ov000_0218048c_7538) &= ~0x8;
    *(int*)(battleUI + 0x914) = 0;
    *(int*)(battleUI + 0x910) = 0;
    PositionPartyMemberPanels_ov000_02174b14(battleUI);
}
