#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/Main/BattleList.h"

struct Struct_ov000_02170fd0;
extern "C" void SyncPartyMemberPanelStatusFlags_ov000_02175754(void* battleUI);
extern "C" int IsPanelMemberIncapacitated_ov000_021719f8(int* panel);
extern "C" void OpenPanelCommandMenu_ov000_02170fd0(struct Struct_ov000_02170fd0* panel, int hasFrame);

struct Struct_ov000_0217fa60 {
    char unknown_0_[0x24];
    unsigned char flags_24_;
    char unknown_25_[0x4c - 0x25];
    int memberIndex_4c_;
#if defined(jpn)
    char unknown_50_[0xc7 - 0x50];
#else
    char unknown1_50_[0x87 - 0x50];
#endif
    unsigned char isInParty_87_;
    char unknown_88_[0x445 - 0x88];
    unsigned char isShown_445_;
    char unknown_446_[0x448 - 0x446];
};

struct Struct_ov000_0217fa60_2 {
    char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};

struct Struct_ov000_0217fa60_3 {
    char unknown_0_[0x6c];
    signed char panelOrder_6c_[4];
    char unknown_70_[0x17c - 0x70];
    int selectedMemberIndex_17c_;
    char unknown_180_[0x958 - 0x180];
    struct Struct_ov000_0217fa60 panels_958_[4];
};

static inline struct Struct_ov000_0217fa60* inline_ov000_0217fa60_2(struct Struct_ov000_0217fa60_3* arg0, int arg1) {
    return &arg0->panels_958_[arg1];
}

static inline int inline_ov000_0217fa60(int arg0) {
    return arg0 >= 0 && arg0 <= 3;
}

// USA: RestartPartyCommandInput_ov000_0217fa60
extern "C" ARM void RestartPartyCommandInput_ov000_0217fa60(struct Struct_ov000_0217fa60_3* battleUI) {
    SyncPartyMemberPanelStatusFlags_ov000_02175754(battleUI);
    for (unsigned char i = 0; i < 4; i++) {
        inline_ov000_0217fa60_2(battleUI, battleUI->panelOrder_6c_[i])->isInParty_87_ = 0;
    }
    struct Struct_ov000_0217fa60_2* party = (struct Struct_ov000_0217fa60_2*)GetParty_02010828(GameState::GetInstance());
    for (unsigned char i = 0; i < party->memberCount_f7c_; i++) {
        inline_ov000_0217fa60_2(battleUI, party->memberObjectIndices_f78_[i])->isInParty_87_ = 1;
    }
    struct Struct_ov000_0217fa60* panel;
    int firstMemberIndex = -1;
    for (int i = 0; i < 4; i++) {
        panel = &battleUI->panels_958_[battleUI->panelOrder_6c_[i]];
        if (panel->memberIndex_4c_ < 0) continue;
        if (panel->isInParty_87_ == 0) continue;
        if (IsPanelMemberIncapacitated_ov000_021719f8((int*)panel)) continue;
        if (panel->isShown_445_ == 0) continue;
        OpenPanelCommandMenu_ov000_02170fd0((struct Struct_ov000_02170fd0*)panel, 0);
        panel->flags_24_ &= ~4;
        if (firstMemberIndex < 0) {
            firstMemberIndex = panel->memberIndex_4c_;
        }
    }
    if (inline_ov000_0217fa60(firstMemberIndex)) {
        battleUI->selectedMemberIndex_17c_ = firstMemberIndex;
    }
}
