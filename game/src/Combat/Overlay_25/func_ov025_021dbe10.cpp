#include "battle-view.h"
#include "Resource/ActionDataTables.h"
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Graphics/TextureArena.h"

#define RG(u, j) (u)

struct TextureVRAMArea_0203d028;
struct BattleAction_ov000_0215440c_2 { unsigned short unknown_0_; };
struct Struct_ov025_021dbe10_2 { unsigned char unknown_0_[0x20]; unsigned short combatantIndex_20_; };
struct Struct_ov025_021d8a40;
struct Struct_ov025_021dbe10_3 {
    unsigned char unknown_0_[0x18];
    unsigned int unknown_18_0_ : 5;
    unsigned int effect_18_5_ : 7;
    unsigned int actionType_19_4_ : 4;
    unsigned int unknown_1a_0_ : 16;
};
struct Struct_ov025_021dbe10_4 {
    unsigned char unknown_0_[0x30];
    SafeAllocator workAllocator_30_;
    unsigned char unknown_44_[RG(0x14c, 0x138) - 0x30 - sizeof(SafeAllocator)];
    unsigned char textureArena_14c_[RG(0x150, 0xe0)];
    char* pBattle_29c_;
    unsigned char unknown_2a0_[8];
    char bactResources_2a8_[0xc04];
    int step_eac_;
    unsigned char unknown_eb0_[RG(0x4874, 0x4ae8)];
    void* pFirstBACTEntry_5724_;
    unsigned char unknown_5728_[0x229];
    unsigned char stagingFlags_5951_;
    unsigned char unknown_5952_[0x14f9];
    unsigned char redirectStep_6e4b_;
    unsigned char unknown_6e4c_[2];
    unsigned char skippedResultStage_6e4e_;
    unsigned char unknown_6e4f_[0xad];
    short reflectTargetIndex_6efc_;
    unsigned char reflectStep_6efe_;
    unsigned char unknown_6eff_[2];
    unsigned char isReflectTargetListDone_6f01_;
    unsigned char unknown_6f02_[0xb6];
    short unknown_6fb8_;
    unsigned char unknown_6fba_[0x1a];
    unsigned char hasLightingFadeStarted_6fd4_;
    unsigned char isCameraSetByScript_6fd5_;
    short weaponHolderIndex_6fd6_;
    unsigned char isSoundStoppedOnMiss_6fd8_;
    unsigned char unknown_6fd9_[3];
    Vector3i effectOffset_6fdc_;
    unsigned char hasEffectOffset_6fe8_;
    unsigned char unknown_6fe9_[3];
    Vector3i unknown_6fec_;
    unsigned char unknown_6ff8_;
    unsigned char isEffectRaised_6ff9_;
    unsigned char unknown_6ffa_[0x74a];
    unsigned char redirectMessageIndices_7744_[3];
};
struct Struct_ov025_021dbe10 { unsigned char unknown_0_[0xc]; int unknown_c_; };
extern "C" Struct_ov025_021dbe10 _ZZ21inline_ov025_021dcf14vE1s;
extern char data_ov025_021ef40c[];
extern char data_ov025_021ef424[];
extern char data_ov025_021ef43c[];
extern int data_ov025_021ef404;
extern "C" void func_ov025_021dee20(Struct_ov025_021dbe10_4*);
extern "C" BattleAction_ov000_0215440c_2* GetCurrentBattleAction_ov000_02160f20(void*);
extern "C" Struct_ov025_021dbe10_2* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2*, int);
extern "C" void func_ov025_021dc0d8(void*);
extern "C" void* func_02048ab4(void*, int);
extern "C" void* func_ov025_021dfa9c(Struct_ov025_021dbe10_4*, char*);
extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char*);
extern "C" void* func_ov000_02169a58(void*, int);
extern "C" void ResetBACTResources_ov025_021e88d8(void*);
extern "C" void func_ov025_021e8a40(char*, int, int);
extern "C" void func_ov025_021e8a4c(char*, int);
extern "C" void StartBACTEntry_ov025_021e8d20(char*, void*);
extern "C" void StageBattleAction_ov025_021db8d8(Struct_ov025_021dbe10_4*);
extern "C" Struct_ov025_021dbe10_3* FindActionData_02079e2c(char*, int);
extern "C" void func_ov025_021d8a40(void*, Struct_ov025_021d8a40*);
extern "C" void AdvanceToNextBattleAction_ov025_021def30(unsigned char*);
static inline int inline_ov000_02156cc4_2(unsigned int arg0) { return arg0 <= 3; }

// USA: StartBattleActionPlayback_ov025_021dbe10
extern "C" ARM void StartBattleActionPlayback_ov025_021dbe10(Struct_ov025_021dbe10_4* battleScene) {
    GameState* gameState = GameState::GetInstance();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    char* battle = battleScene->pBattle_29c_;
    battleScene->workAllocator_30_.Reset();
    ((TextureArena*)((TextureVRAMArea_0203d028*)battleScene->textureArena_14c_))->Reset();
    func_ov025_021dee20(battleScene);
    BattleAction_ov000_0215440c_2* action = GetCurrentBattleAction_ov000_02160f20(battleScene);
    if (!action) return;
    Struct_ov025_021dbe10_2* actor = GetActionActor_ov000_02160094(action, 0);
    if (!actor) return;
    BattleView::Start(action);
    battleScene->redirectStep_6e4b_ = 0;
    battleScene->skippedResultStage_6e4e_ = 0;
    battleScene->reflectTargetIndex_6efc_ = -1;
    battleScene->reflectStep_6efe_ = 0;
    battleScene->weaponHolderIndex_6fd6_ = -1;
    battleScene->isSoundStoppedOnMiss_6fd8_ = 0;
    battleScene->unknown_6fb8_ = -1;
    battleScene->isReflectTargetListDone_6f01_ = 0;
    battleScene->hasLightingFadeStarted_6fd4_ = 0;
    Vector3i zeroVector = {};
    battleScene->effectOffset_6fdc_ = zeroVector;
    battleScene->hasEffectOffset_6fe8_ = 0;
    battleScene->unknown_6fec_ = zeroVector;
    battleScene->unknown_6ff8_ = 0;
    battleScene->isEffectRaised_6ff9_ = 0;
    battleScene->redirectMessageIndices_7744_[0] = 0xff;
    battleScene->redirectMessageIndices_7744_[1] = 0xff;
    battleScene->redirectMessageIndices_7744_[2] = 0xff;
    battleScene->stagingFlags_5951_ &= ~4;
    _ZZ21inline_ov025_021dcf14vE1s.unknown_c_ = 0;
    func_ov025_021dc0d8(battleScene);
    int isCameraFlagCleared = 1;
    GameObject* actorCombatant = gameState->GetCombatantByIndex(actor->combatantIndex_20_);
    if (actorCombatant) {
        int actionId = action->unknown_0_;
        if (actionId == 0x3ae) isCameraFlagCleared = 0;
        void* bactEntry = func_02048ab4(actorCombatant, actionId);
        void* secondHitEntry = func_ov025_021dfa9c(battleScene, battleScene->pBattle_29c_);
        if (secondHitEntry) bactEntry = secondHitEntry;
        if (GetUnwinnableBattleKind_ov000_0215fc60(battle) && actor->combatantIndex_20_ == 0)
            bactEntry = func_ov000_02169a58(battleScene->pFirstBACTEntry_5724_, 0xdd);
        if (bactEntry) {
            ResetBACTResources_ov025_021e88d8(battleScene->bactResources_2a8_);
            func_ov025_021e8a40(battleScene->bactResources_2a8_, (int)&battleScene->workAllocator_30_, (int)battleScene->textureArena_14c_);
            func_ov025_021e8a4c(battleScene->bactResources_2a8_, (int)battleScene->pBattle_29c_);
            StartBACTEntry_ov025_021e8d20(battleScene->bactResources_2a8_, bactEntry);
            StageBattleAction_ov025_021db8d8(battleScene);
        } else {
            Struct_ov025_021dbe10_3* actionData = FindActionData_02079e2c((char*)GetActionTables_020797dc(), (short)actionId);
            if (actionData) {
                if (actionData->effect_18_5_ == 0x22) func_ov025_021d8a40(battleScene, (Struct_ov025_021d8a40*)action);
                else {
                    char path[0x50];
                    if (actionData->actionType_19_4_ == 2) sprintf(path, data_ov025_021ef40c);
                    else if ((actionData->actionType_19_4_ == 1 || actionData->actionType_19_4_ == 4) && inline_ov000_02156cc4_2(actor->combatantIndex_20_))
                        sprintf(path, data_ov025_021ef424);
                    else sprintf(path, data_ov025_021ef43c);
                    data_ov025_021ef404 = backgroundLoader->QueueLoadFile(path, 0);
                    battleScene->step_eac_ = 4;
                }
            }
        }
    }
    if (isCameraFlagCleared) battleScene->isCameraSetByScript_6fd5_ = 0;
    if (battleScene->step_eac_ == 1) AdvanceToNextBattleAction_ov025_021def30((unsigned char*)battleScene);
}
