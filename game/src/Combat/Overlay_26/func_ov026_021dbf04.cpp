#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_ov000_02160fd4 func_ov000_02162740
#endif

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

struct Struct_ov026_021d8ba0_6;
struct Struct_ov000_02176038;

struct Struct_ov026_021d8ba0 {
    unsigned char unknown_0_[4];
    signed char targetMemberIndex_4_;
    unsigned short itemId_6_;
    unsigned short actionId_8_;
};

struct Struct_ov026_021d8ba0_5 {
    char unknown_0_[0xf78];
    signed char unknown_f78_[4];
    unsigned char memberCount_f7c_;
};

struct Struct_ov000_0217e870_2 {
    char unknown_0_[0x8];
    unsigned short fieldMonsterId_8_;
};

struct Struct_ov026_021d8ba0_4 {
    char unknown_0_[0xb8];
};

struct BattleScene_ov000_02160da0 {
#if defined(jpn)
    char unknown_0_[0x21c];
#else
    char unknown1_0_[0x2a0];
#endif

    Struct_ov000_0217e870_2* unknown_2a0_;
    char unknown_2a4_[0xc08];
    int step_eac_;
#if defined(jpn)
    char unknown_e2c_[0x28f0];
#else
    char unknown_eb0_[0x28b0];
#endif

    Struct_ov026_021d8ba0_4 unknown_3760_;
#if defined(jpn)
    char unknown_37d4_[0x1f14];
#else
    char unknown_3818_[0x1cdc];
#endif

    int isMemberInputDone_54f4_[4];
#if defined(jpn)
    char unknown_56f8_[0xec];
#else
    char unknown_5504_[0xf0];
#endif

    int flags_55f4_;
    char unknown_55f8_[0x2137];
    unsigned char unknown_772f_;
    char unknown_7730_[0x4];
    int savedFlags_7734_;
    unsigned int unknown_7738_;
};

extern "C" Struct_ov026_021d8ba0_6* FindPartyMemberPanel_ov026_021dae60(Struct_ov026_021d8ba0_4* battleUI, int memberIndex);
extern "C" int func_ov000_02160fd4(void* arg0, int arg1);
extern "C" void SetBattleSceneFlags_ov000_02160fa8(void* battleScene, int flags);
extern "C" void* func_020d6c00();
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" void func_ov000_02176038(Struct_ov000_02176038* arg0);

extern "C" {
void* memset(void*, int, unsigned int);
void func_ov000_0217fcc4(Struct_ov026_021d8ba0_4*, int);
void ClearPanelCommand_ov000_0217f518(Struct_ov026_021d8ba0_6*);
void GetPartyMemberCommand_ov000_02162c14(BattleScene_ov000_02160da0*, int, Struct_ov026_021d8ba0*);
void func_ov017_021c6814(unsigned short, unsigned short, Struct_ov026_021d8ba0*, unsigned char, int, int);
}

// USA: RestartBattleCommandInput_ov026_021dbf04
extern "C" ARM void RestartBattleCommandInput_ov026_021dbf04(BattleScene_ov000_02160da0* battleScene) {
    Struct_ov026_021d8ba0 command;

    int step = battleScene->step_eac_;
    if (step == 0) {
        battleScene->step_eac_ = 0;
    } else if (step != 0 && step != 1 && step != 2) {
        battleScene->step_eac_ = 3;
    }

    func_ov000_0217fcc4(&battleScene->unknown_3760_, -1);
    battleScene->unknown_772f_ = 0;
    memset(battleScene->isMemberInputDone_54f4_, 0, sizeof(battleScene->isMemberInputDone_54f4_));

    Struct_ov026_021d8ba0_5* party = (Struct_ov026_021d8ba0_5*)GetParty_02010828(GameState::GetInstance());
    for (int i = 0; i < party->memberCount_f7c_; i++) {
        int memberIndex = party->unknown_f78_[i];
        Struct_ov026_021d8ba0_6* panel = FindPartyMemberPanel_ov026_021dae60(&battleScene->unknown_3760_, memberIndex);
        if (panel != NULL) {
            ClearPanelCommand_ov000_0217f518(panel);
            GetPartyMemberCommand_ov000_02162c14(battleScene, memberIndex, &command);
            func_ov017_021c6814(battleScene->unknown_2a0_->fieldMonsterId_8_, memberIndex, &command, 0, -1, 0);
        }
    }

    int isUnloadRequested = func_ov000_02160fd4(battleScene, 0x2000000);
    battleScene->flags_55f4_ = battleScene->savedFlags_7734_;
    if (isUnloadRequested) {
        SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x2000000);
    }
    SetGlobalFlags_020466e4((unsigned int*)func_020d6c00(), battleScene->unknown_7738_);
    func_ov000_02176038((Struct_ov000_02176038*)&battleScene->unknown_3760_);
}
