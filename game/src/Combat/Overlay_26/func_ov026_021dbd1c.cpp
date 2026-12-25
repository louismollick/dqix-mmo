#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_ov000_02161e30;
struct BattleSetup_020a36a8;
struct Struct_0207da94;
struct BattleJoinRecord_0207d7f4;
struct Struct_ov000_0216377c;

struct Struct_ov000_0217e870_2 {
    char unknown_0_[0x8];
    unsigned short fieldMonsterId_8_;
    char unknown_a_[0x20];
    signed char unknown_2a_;
};

struct Struct_ov026_021d8ba0_4 {
    char unknown_0_[0xb8];
};

struct BattleScene_ov000_02160da0 {
#if defined(jpn)
    char unknown_0_[0x218];
#else
    char unknown1_0_[0x29c];
#endif

    Struct_ov000_02161e30* pBattle_29c_;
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
    char unknown_37d4_[0x4164];
#else
    char unknown_3818_[0x3f30];
#endif

    unsigned char hasBattleMemberLeft_7748_;
};

extern "C" char GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void* GetBattleJoinTable_0207d78c();
extern "C" int IsProtagonistBattleOwner_020a36a8(BattleSetup_020a36a8* battleSetup);
extern "C" unsigned char func_0207db58(BattleJoinRecord_0207d7f4* arg0, unsigned short arg1, char arg2);
extern "C" void func_ov000_0216377c(Struct_ov000_0216377c* arg0, unsigned char arg1);
extern "C" void func_ov017_021cc050(unsigned short arg0);

extern "C" {
int IsPartyMemberInBattle_020a35e0(Struct_ov000_0217e870_2* battleSetup, unsigned char partyMemberIndex);
void RemovePartyMemberFromBattle_020a367c(Struct_ov000_0217e870_2* battleSetup, unsigned char partyMemberIndex);
void RemoveMemberFromBattleJoinTable_0207da94(void* record, unsigned char memberIndex);
void func_ov017_02191b40(GameResources* arg0, int arg1);
int* func_0202ae18();
int IsNotLocalWirelessGuest_0202c508(int*);
void RemovePartyMemberPanel_ov000_02174a50(Struct_ov026_021d8ba0_4*, int);
void func_ov017_021c9b90(unsigned short, int);
void func_ov000_0215fb04(Struct_ov000_02161e30*, int);
void RestartBattleCommandInput_ov026_021dbf04(BattleScene_ov000_02160da0*);
}

// USA: RemoveMemberFromBattle_ov026_021dbd1c
extern "C" ARM void RemoveMemberFromBattle_ov026_021dbd1c(BattleScene_ov000_02160da0* battleScene, int memberIndex, int isCommandInputRestarted) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov000_0217e870_2* battleSetup = battleScene->unknown_2a0_;
    Struct_ov026_021d8ba0_4* battleUI = &battleScene->unknown_3760_;
    Struct_ov000_02161e30* battle = battleScene->pBattle_29c_;
    void* battleJoinTable = GetBattleJoinTable_0207d78c();
    int* wireless = func_0202ae18();
    GameResources* gameResources = GetGameResources();
    int isMemberInBattle = 0;

    if (IsPartyMemberInBattle_020a35e0(battleSetup, memberIndex)) {
        isMemberInBattle = 1;
        battleScene->hasBattleMemberLeft_7748_ = 1;
    }
    RemovePartyMemberPanel_ov000_02174a50(battleUI, memberIndex);
    RemovePartyMemberFromBattle_020a367c(battleSetup, memberIndex);
    RemoveMemberFromBattleJoinTable_0207da94(battleJoinTable, memberIndex);
    func_ov017_02191b40(gameResources, memberIndex);

    if (memberIndex == battleSetup->unknown_2a_) {
        if (IsNotLocalWirelessGuest_0202c508(wireless)) {
            func_ov000_0216377c((Struct_ov000_0216377c*)battleScene, func_0207db58((BattleJoinRecord_0207d7f4*)battleJoinTable, battleSetup->fieldMonsterId_8_, GetProtagonistObjectIndex_020100a8(gameState)));
        } else {
            func_ov017_021c9b90(battleSetup->fieldMonsterId_8_, memberIndex);
        }
    }
    func_ov000_0215fb04(battle, memberIndex);

    if (isCommandInputRestarted && battleScene->step_eac_ != 0x11 && isMemberInBattle && IsProtagonistBattleOwner_020a36a8((BattleSetup_020a36a8*)battleSetup)) {
        RestartBattleCommandInput_ov026_021dbf04(battleScene);
        func_ov017_021cc050(battleSetup->fieldMonsterId_8_);
    }
}
