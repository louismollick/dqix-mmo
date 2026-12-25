#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0208a9b4 func_0208b2a8
#endif

#if defined(jpn)
#define func_ov000_02160fd4 func_ov000_02162740
#endif

extern "C" void SetBattleSceneFlags_ov000_02160fa8(void* battleScene, int flags);
extern "C" int func_ov000_02160fd4(void* arg0, int arg1);
extern "C" int RemoveDepartedPlayer_ov017_02195658(GameResources* gameResources);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);
extern "C" void RemovePartyMemberFromBattle_020a367c(unsigned char* battleSetup, int partyMemberIndex);

extern "C" void func_ov017_021c8b78(unsigned short arg0);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void func_ov000_0215f03c(struct Struct_02000c9c_33* arg0);
extern "C" void func_ov000_021663a0(struct Struct_ov000_021640dc_4* arg0);
extern "C" void SetUpCombatants_ov000_02164d74(struct Struct_ov000_021640dc_4* battleScene);
extern "C" void func_ov000_021674f4(unsigned char* arg0, int arg1);
extern "C" unsigned char* func_0208a9b4(void);
extern "C" void func_0208b4c0(unsigned char* arg0);
extern "C" void SetBattleSceneState_ov000_02160d80(void* battleScene, int state);
extern "C" void func_ov000_021750e4(void* arg0);
extern "C" void RefreshPartyMemberPanelPoisonTypes_ov000_021760d4(void* battleUI);

struct Struct_ov000_021640dc {
    unsigned char unknown_0_;
    unsigned char aliveEnemyCount_1_0_ : 4;
    unsigned char unknown_1_4_ : 4;
};

struct Struct_02000c9c_33 {
    char unknown_0_[0x81b0];
    struct Struct_ov000_021640dc unknown_81b0_;
};

struct Struct_ov000_021640dc_2 {
    char unknown_0_[8];
    unsigned short fieldMonsterId_8_;
    char unknown_a_[2];
    int scriptedBattleId_c_;
    char unknown_10_[0x2a - 0x10];
    signed char ownerObjectIndex_2a_;
    char unknown_2b_;
    int isJoiningLate_2c_;
    int isLateJoinPending_30_;
};

struct Struct_ov000_021640dc_3 {
    char unknown_0_[0x1b];
    signed char ownerObjectIndex_1b_;
    char unknown_1c_[4];
    int scriptedBattleId_20_;
    unsigned short fieldMonsterId_24_;
};

struct Struct_ov000_021640dc_4 {
#if defined(jpn)
    char unknown_0_[0x218];
#else
    char unknown1_0_[0x29c];
#endif
    struct Struct_02000c9c_33* pBattle_29c_;
    struct Struct_ov000_021640dc_2* pBattleSetup_2a0_;
#if defined(jpn)
    char unknown_220_[0x371c - 0x220];
#else
    char unknown_2a4_[0x3760 - 0x2a4];
#endif
    struct Struct_ov000_021640dc_3 battleUI_3760_;
#if defined(jpn)
    char unknown_3744_[0x56b0 - 0x3744];
#else
    char unknown_3788_[0x54bc - 0x3788];
#endif
    unsigned char aliveEnemyCount_54bc_;
};

static inline void inline_ov000_02163db4(unsigned char* arg0, unsigned char arg1) {
    RemovePartyMemberFromBattle_020a367c(arg0, arg1);
}

static inline struct Struct_ov000_021640dc* inline_ov000_021640dc(struct Struct_02000c9c_33* arg0) {
    return &arg0->unknown_81b0_;
}

// USA: FinishBattleSetup_ov000_021640dc
extern "C" ARM void FinishBattleSetup_ov000_021640dc(struct Struct_ov000_021640dc_4* battleScene) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    if (gameResources->unknown_42e2_ != 0) {
        SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x2000000);
        return;
    }
    struct Struct_ov000_021640dc_2* battleSetup = battleScene->pBattleSetup_2a0_;
    int departedMemberIndex = RemoveDepartedPlayer_ov017_02195658(gameResources);
    if (IsPartyMemberInBattle_020a35e0((unsigned char*)battleSetup, departedMemberIndex)) {
        if (battleSetup->ownerObjectIndex_2a_ == departedMemberIndex) {
            SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x2000000);
            func_ov017_021c8b78(battleSetup->fieldMonsterId_8_);
        }
        inline_ov000_02163db4((unsigned char*)battleSetup, departedMemberIndex);
        return;
    }
    if (!func_ov000_02160fd4(battleScene, 4)) {
        return;
    }
    if (!func_ov000_02160fd4(battleScene, 0x200000)) {
        return;
    }
    if (battleScene->pBattleSetup_2a0_->ownerObjectIndex_2a_ != GetProtagonistObjectIndex_020100a8(gameState)) {
        func_ov000_0215f03c(battleScene->pBattle_29c_);
    }
    func_ov000_021663a0(battleScene);
    SetUpCombatants_ov000_02164d74(battleScene);
    battleScene->pBattleSetup_2a0_->isLateJoinPending_30_ = 0;
    func_ov000_021674f4((unsigned char*)battleScene, battleScene->pBattleSetup_2a0_->isJoiningLate_2c_ == 0);
    func_0208b4c0(func_0208a9b4());
    SetBattleSceneState_ov000_02160d80(battleScene, 7);
    SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x10000);
    SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x40000000);
    battleScene->battleUI_3760_.fieldMonsterId_24_ = battleScene->pBattleSetup_2a0_->fieldMonsterId_8_;
    battleScene->aliveEnemyCount_54bc_ = inline_ov000_021640dc(battleScene->pBattle_29c_)->aliveEnemyCount_1_0_;
    battleScene->battleUI_3760_.scriptedBattleId_20_ = battleScene->pBattleSetup_2a0_->scriptedBattleId_c_;
    battleScene->battleUI_3760_.ownerObjectIndex_1b_ = battleScene->pBattleSetup_2a0_->ownerObjectIndex_2a_;
    func_ov000_021750e4(&battleScene->battleUI_3760_);
    RefreshPartyMemberPanelPoisonTypes_ov000_021760d4(&battleScene->battleUI_3760_);
    ClearFlags00(gameResources, 0x10);
}
