#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_ov017_021901ac func_ov017_02190d90
#endif

struct Struct_ov000_02164d74 {
    char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};

struct Struct_ov000_02164d74_2 {
    char unknown_0_[0x2c];
    int isJoiningLate_2c_;
    int isLateJoinPending_30_;
};

struct Struct_ov000_02164d74_3 {
    char unknown_0_[0x14];
    unsigned int statusFlags_14_;
};

struct Struct_ov000_02164d74_4 {
    Object3D obj3D_0_;
    char unknown_ac_[0xc1 - sizeof(Object3D)];
    unsigned char unknown_c1_0_ : 2;
    unsigned char unknown_c1_2_ : 6;
    char unknown_c2_[0x130 - 0xc2];
    char* pStatus_130_;
    char* pBaseStats_134_;
    struct Struct_ov000_02164d74_3* pCurrentStats_138_;
#if defined(jpn)
    char unknown_13c_[0x180 - 0x13c];
#else
    char unknown1_13c_[0x18c - 0x13c];
#endif
    unsigned int memberFlags_18c_;
};

struct Struct_ov000_02164d74_5 {
#if defined(jpn)
    char unknown_0_[0x218];
#else
    char unknown1_0_[0x29c];
#endif
    int pBattle_29c_;
    struct Struct_ov000_02164d74_2* pBattleSetup_2a0_;
    char unknown_2a4_[0xec8 - 0x2a4];
    unsigned short currentZoneID_ec8_;
#if defined(jpn)
    char unknown_e46_[0x371c - 0xe46];
    char battleUI_3760_[0x79c2 - 0x371c];
#else
    char unknown_eca_[0x3760 - 0xeca];
    char battleUI_3760_[0x77d2 - 0x3760];
#endif
    unsigned char hasSetUpCombatants_77d2_;
    char unknown_77d3_;
    unsigned char livingEnemyMask_77d4_;
};

struct Struct_02010604;

extern "C" void GetCombatantSlots_ov000_02163524(void*);
extern "C" void func_ov000_0217feb0(void* arg0, unsigned char arg1, int arg2);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char*, unsigned char);
extern "C" void RemovePartyMemberPanel_ov000_02174a50(void* battleUI, int memberIndex);
extern "C" struct Struct_ov000_02164d74_4* GetEnemyByIndex_0200fea4(GameState* gameState, int index);
extern "C" void SetMotion_02033b88(Struct_02010604*, int);
extern "C" void func_02089560(char* arg0, char* arg1, char* arg2);
extern "C" void func_0208936c(char* arg0, char* arg1, char* arg2);
void ApplyCombatantBuffs(int unused, int combatantId);
extern "C" void AddPartyMemberPanel_ov000_02174738(void* battleUI, int memberIndex);
extern "C" void AttachPartyMemberWeapon_ov017_021917f0(int memberIndex, int isHeld);
extern "C" void ArrangePartyLineup_ov000_021675a0(struct Struct_ov000_02164d74_5* battleScene);
extern "C" void PlacePartyInFormation_ov000_021676a8(struct Struct_ov000_02164d74_5* battleScene);
extern "C" void func_ov017_021901ac(void* arg0);
extern "C" void SetCombatantOffBattlefield_02049f3c(unsigned char* combatant);
extern "C" void ArrangeEnemyLineup_ov000_021677fc(struct Struct_ov000_02164d74_5* battleScene);
extern "C" void func_ov000_02167cd4(struct Struct_ov000_02164d74_5* arg0);
extern "C" void MoveAllCombatantsToCellPositions_ov000_02167dd8(unsigned char* battleScene);
extern "C" void SetBattleSceneFlags_ov000_02160fa8(void* battleScene, int flags);

#define REG_POWCNT1 (*(volatile unsigned short*)0x04000304)

// USA: SetUpCombatants_ov000_02164d74
extern "C" ARM void SetUpCombatants_ov000_02164d74(struct Struct_ov000_02164d74_5* battleScene) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    GetCombatantSlots_ov000_02163524(battleScene);
    struct Struct_ov000_02164d74* party = (Struct_ov000_02164d74*)GetParty_02010828(gameState);
    int i;
    for (i = 0; i < party->memberCount_f7c_; i++) {
        func_ov000_0217feb0(battleScene->battleUI_3760_, 1, party->memberObjectIndices_f78_[i]);
    }
    REG_POWCNT1 |= 0x8000;
    for (i = 0; i < 4; i++) {
        if (!IsPartyMemberInBattle_020a35e0((unsigned char*)battleScene->pBattleSetup_2a0_, i)) {
            RemovePartyMemberPanel_ov000_02174a50(battleScene->battleUI_3760_, i);
            continue;
        }
        struct Struct_ov000_02164d74_4* member = (Struct_ov000_02164d74_4*)GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
        if (member == NULL) {
            continue;
        }
        member->obj3D_0_.MakeVisible();
        member->unknown_c1_0_ |= 3;
        SetMotion_02033b88((Struct_02010604*)member, 0);
        member->obj3D_0_.SetField06(battleScene->currentZoneID_ec8_);
        if (battleScene->pBattleSetup_2a0_->isLateJoinPending_30_ != 0) {
            func_02089560((char*)member->pCurrentStats_138_, member->pStatus_130_, member->pBaseStats_134_);
            ApplyCombatantBuffs(battleScene->pBattle_29c_, (short)i);
        } else {
            func_0208936c((char*)member->pCurrentStats_138_, member->pStatus_130_, member->pBaseStats_134_);
        }
        if (!(member->pCurrentStats_138_->statusFlags_14_ & 1)) {
            member->memberFlags_18c_ &= ~1;
        } else {
            SetMotion_02033b88((Struct_02010604*)member, 4);
        }
        AddPartyMemberPanel_ov000_02174738(battleScene->battleUI_3760_, i);
        AttachPartyMemberWeapon_ov017_021917f0(i, 1);
    }
    battleScene->hasSetUpCombatants_77d2_ = 1;
    ArrangePartyLineup_ov000_021675a0(battleScene);
    PlacePartyInFormation_ov000_021676a8(battleScene);
    func_ov017_021901ac(gameResources);
    ClearFlags04(gameResources, 4);
    if (battleScene->pBattleSetup_2a0_->isJoiningLate_2c_ != 0) {
        unsigned char livingEnemyMask = battleScene->livingEnemyMask_77d4_;
        for (i = 0; i < 8; i++) {
            struct Struct_ov000_02164d74_4* enemy = GetEnemyByIndex_0200fea4(gameState, i + 0xc0);
            if (enemy != NULL && !(livingEnemyMask & (1 << i))) {
                enemy->obj3D_0_.MakeHidden();
                SetCombatantOffBattlefield_02049f3c((unsigned char*)enemy);
            }
        }
    }
    ArrangeEnemyLineup_ov000_021677fc(battleScene);
    func_ov000_02167cd4(battleScene);
    MoveAllCombatantsToCellPositions_ov000_02167dd8((unsigned char*)battleScene);
    SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x200);
}
