#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define data_ov025_021ef538 data_ov025_021ef818
#define data_ov025_021ef8de data_ov025_021efba0
#endif

struct EffectParams_02078398_2 {
    unsigned char unknown_0_;
    unsigned char unknown_1_[0xf];
    unsigned char animationFlags_10_;
    unsigned char isFixedView_11_0_ : 1;
    unsigned char isViewRelative_11_1_ : 1;
    unsigned char isClipped_11_2_ : 1;
    unsigned char unknown_11_3_ : 1;
    unsigned char isLifetimeOverridden_11_4_ : 1;
    unsigned char isKeptAlive_11_5_ : 1;
    unsigned char isWrappedWithShip_11_6_ : 1;
    unsigned char isWrappedWithStarflight_11_7_ : 1;
    short startDelay_12_;
    short parentObjectIndex_14_;
    short parentBoneIndex_16_;
    short lifetime_18_;
    short soundEffectIndex_1a_;
    short soundEffectTime_1c_;
    short unknown_1e_;
    int unknown_20_; int velocityY_24_; int velocityZ_28_; int unknown_2c_; int positionY_30_;
    int positionZ_34_; int unknown_38_; int rotationY_3c_; int rotationZ_40_;
    int unknown_44_; int scaleY_48_; int scaleZ_4c_;
};

struct Struct_ov025_021e9778_7 {
    int opcode_0_;
    struct Struct_ov025_021e9778_7* pNext_4_;
};

struct Struct_ov025_021e9778_8 {
    unsigned short actionId_0_;
    unsigned char unknown_2_[8];
    unsigned char flags_a_;
};

struct BattleAction_ov000_0215440c_2;
struct ActionActor_ov000_02160094;
struct Struct_ov025_021e9778_9;
struct Struct_ov025_021e9778;
struct Struct_ov025_021e9778_2;
struct Struct_ov025_021e9778_3;
struct Struct_ov025_021e9778_4;
struct Struct_ov025_021e9778_5;
struct Struct_ov025_021e9778_6 {
    unsigned int unknown_0_0_ : 12;
    unsigned int actionType_1_4_ : 4;
    unsigned int unknown_2_0_ : 16;
};

typedef int (*Type_02000c9c_17)(struct Struct_ov025_021e9778_7*, struct Struct_ov025_021e9778_8*, void*, int);

extern "C" void* GetBattleScene_ov000_02160130(void);
extern "C" void* func_ov000_02160f00(void* arg0);
extern "C" void* GetCurrentBattleAction_ov000_02160f20(void* battleScene);
extern "C" ActionActor_ov000_02160094* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2* action, int index);
extern "C" void InitEffectParams_02078484(EffectParams_02078398_2* params);
extern "C" void* GetBattleCamera_ov000_02160f14(void* battleScene);
extern "C" void ShakeCamera_0202ea10(unsigned char* camera, int amplitude, int duration);
extern "C" short GetDampedEnemySizeScale_ov000_0216352c(int combatantIndex, float threshold, float excessScale);
extern "C" void PlayEffect_02057fb4(void* effectManager, int effectId, void* params);
extern "C" void* GetEffectManager_02057924(void);
extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState* gameState, int index);
extern "C" void func_ov025_021eb6fc(Struct_ov025_021e9778_9* arg0, int arg1);
extern "C" int func_ov025_021eb46c(Struct_ov025_021e9778* arg0);
extern "C" int func_ov025_021eb204(Struct_ov025_021e9778_2* arg0);
extern "C" void UpdateBACTActionMessages_ov025_021e9b2c(Struct_ov025_021e9778_3* bactResources);
extern "C" void func_ov025_021ebb90(Struct_ov025_021e9778_4* arg0);
extern "C" void func_ov025_021e9a94(Struct_ov025_021e9778_5* arg0);
extern "C" char* strcpy(char* arg0, const char* arg1);

extern void* data_ov025_021ef994;
extern Type_02000c9c_17 data_ov025_021ef538[];
extern unsigned int data_ov025_021ef9a4;
extern char data_ov025_021ef8de[];

// USA: UpdateBACTPlayback_ov025_021e9778
extern "C" ARM void UpdateBACTPlayback_ov025_021e9778(void* state) {
    unsigned char* stateBytes = (unsigned char*)state;
    GameState* gameState = GameState::GetInstance();
    void* battleScene = GetBattleScene_ov000_02160130();
    void* motionQueue = func_ov000_02160f00(battleScene);
    struct Struct_ov025_021e9778_8* action = (struct Struct_ov025_021e9778_8*)GetCurrentBattleAction_ov000_02160f20(battleScene);
    data_ov025_021ef994 = state;
    if ((*(unsigned short*)(stateBytes + 0x5ce)) != 0) {
        unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
        if (deltaTime < (unsigned int)(*(unsigned short*)(stateBytes + 0x5ce))) {
            (*(unsigned short*)(stateBytes + 0x5ce)) = (unsigned short)((*(unsigned short*)(stateBytes + 0x5ce)) - deltaTime);
            return;
        }
        (*(unsigned short*)(stateBytes + 0x5ce)) = 0;
        func_ov025_021eb6fc((Struct_ov025_021e9778_9*)state, 0);
    }
    if ((*(unsigned char*)(stateBytes + 0x839)) == 0) {
        return;
    }
    if (func_ov025_021eb46c((Struct_ov025_021e9778*)state) != 0) {
        return;
    }
    if (func_ov025_021eb204((Struct_ov025_021e9778_2*)state) != 0) {
        return;
    }
    while ((*(Struct_ov025_021e9778_7**)(stateBytes + 0x4)) != 0) {
        int commandResult;
        if ((*(unsigned short*)(stateBytes + 0x57c)) != 0) {
            if ((*(Struct_ov025_021e9778_7**)(stateBytes + 0x4))->opcode_0_ == 0xa) {
                commandResult = data_ov025_021ef538[(*(Struct_ov025_021e9778_7**)(stateBytes + 0x4))->opcode_0_]((*(Struct_ov025_021e9778_7**)(stateBytes + 0x4)), action, motionQueue, (*(int*)(stateBytes + 0xc)));
            } else {
                commandResult = 1;
            }
        } else {
            if ((*(Struct_ov025_021e9778_7**)(stateBytes + 0x4))->opcode_0_ == 0xb) {
                commandResult = 0;
                (*(Struct_ov025_021e9778_7**)(stateBytes + 0x4)) = 0;
            } else {
                commandResult = data_ov025_021ef538[(*(Struct_ov025_021e9778_7**)(stateBytes + 0x4))->opcode_0_]((*(Struct_ov025_021e9778_7**)(stateBytes + 0x4)), action, motionQueue, (*(int*)(stateBytes + 0xc)));
            }
        }
        if (commandResult == 0) {
            break;
        }
        if (commandResult == -1) {
            (*(Struct_ov025_021e9778_7**)(stateBytes + 0x4)) = (*(Struct_ov025_021e9778_7**)(stateBytes + 0x4))->pNext_4_;
            break;
        }
        (*(Struct_ov025_021e9778_7**)(stateBytes + 0x4)) = (*(Struct_ov025_021e9778_7**)(stateBytes + 0x4))->pNext_4_;
    }
    UpdateBACTActionMessages_ov025_021e9b2c((Struct_ov025_021e9778_3*)state);
    func_ov025_021ebb90((Struct_ov025_021e9778_4*)(stateBytes + 0x22c));
    data_ov025_021ef9a4 &= ~4;
    if ((*(int*)(stateBytes + 0x224)) != 0) {
        func_ov025_021e9a94((Struct_ov025_021e9778_5*)state);
    }
    if (*(void**)(stateBytes + 8) != NULL && ((Struct_ov025_021e9778_6*)((char*)*(void**)(stateBytes + 8) + 0x18))->actionType_1_4_ == 2) {
        int actorIndex = *(unsigned short*)((char*)GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, 0) + 0x20);
        int isCastEffectSkipped = 0;
        GameState* currentGameState = GameState::GetInstance();
        int isActorEnemy = (actorIndex >= 0xc0 && actorIndex <= 0xc7);
        if (isActorEnemy != 0) {
            GameObject* enemy = GetEnemyByIndex_0200fea4(currentGameState, actorIndex);
            if (enemy != 0) {
                short monsterId = enemy->obj3D_.unknown_2_;
                if (monsterId == 0x200 || (unsigned int)(monsterId - 0x289) <= 4) {
                    isCastEffectSkipped = 1;
                } else {
                    if (monsterId == 0xb9 && action->actionId_0_ == 0x247) {
                        isCastEffectSkipped = 1;
                    }
                }
            }
        }
        if (isCastEffectSkipped == 0 && (data_ov025_021ef9a4 & 0x200) && !(data_ov025_021ef9a4 & 0x400)) {
            void* effectManager = GetEffectManager_02057924();
            struct EffectParams_02078398_2 effectParams;
            InitEffectParams_02078484(&effectParams);
            effectParams.parentObjectIndex_14_ = *(unsigned short*)((char*)GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, 0) + 0x20);
            if (action->flags_a_ & 1) {
                strcpy((char*)&effectParams, data_ov025_021ef8de);
                unsigned char* battleCamera = (unsigned char*)GetBattleCamera_ov000_02160f14(battleScene);
                ShakeCamera_0202ea10(battleCamera, 0x199, 0x3e8);
            }
            int isCasterEnemy = (actorIndex >= 0xc0 && actorIndex <= 0xc7);
            if (isCasterEnemy != 0) {
                short scale = GetDampedEnemySizeScale_ov000_0216352c(actorIndex, 1.0f, 0.5f);
                effectParams.unknown_44_ = scale;
                effectParams.scaleY_48_ = scale;
                effectParams.scaleZ_4c_ = scale;
            }
            PlayEffect_02057fb4(effectManager, 4, &effectParams);
            data_ov025_021ef9a4 |= 0x400;
        }
    }
    data_ov025_021ef9a4 &= ~8;
}
