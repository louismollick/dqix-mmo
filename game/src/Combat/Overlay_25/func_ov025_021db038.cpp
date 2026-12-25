#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "Memory/SafeAllocator.h"
#include <std_library_functions.h>
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_ov000_02160fd4 func_ov000_02162740
#endif

struct Struct_ov000_02161e30 { char unknown_0_[0x8e14]; signed char unknown_8e14_; char unknown_8e15_[0xb]; int turnCount_8e20_; int unknown_8e24_; };
struct Struct_ov025_021db038 {
    int unknown_0_;
    char unknown_4_[0x80];
    int unknown_84_;
    char unknown_88_[0x18];
    unsigned char isLoaded_a0_;
    unsigned char unknown_a1_;
};
struct Struct_ov000_021537b8 {
    char unknown_0_[0x30]; SafeAllocator workAllocator_30_;
#if defined(jpn)
    char unknown_44_[0x138-0x30-sizeof(SafeAllocator)]; char textureArena_14c_[0x218-0x138];
#else
    char unknown1_44_[0x14c-0x30-sizeof(SafeAllocator)]; char textureArena_14c_[0x29c-0x14c];
#endif

#if defined(jpn)
    Struct_ov000_02161e30* pBattle_29c_; char unknown_21c_[8]; char bactResources_2a8_[0x9bc-0x224];
#else
    Struct_ov000_02161e30* pBattle_29c_; char unknown_2a0_[8]; char bactResources_2a8_[0xa40-0x2a8];
#endif

#if defined(jpn)
    Struct_ov025_021db038 actionMessages_a40_; char unknown_a60_[0xaac-0xa60];
#else
    Struct_ov025_021db038 actionMessages_a40_; char unknown_ae4_[0xb30-0xae4];
#endif

#if defined(jpn)
    char combatantMotionQueue_b30_[0xb94-0xaac]; char battleCamera_c18_[0xdf4-0xb94];
#else
    char combatantMotionQueue_b30_[0xc18-0xb30]; char battleCamera_c18_[0xe78-0xc18];
#endif

#if defined(jpn)
    unsigned char isActorTargetViewActive_e78_; char unknown_df5_[0xe28-0xdf5]; int step_eac_;
#else
    unsigned char isActorTargetViewActive_e78_; char unknown_e79_[0xeac-0xe79]; int step_eac_;
#endif

#if defined(jpn)
    char unknown_e2c_[0x57c8-0xe2c]; int actionIndex_55d8_;
#else
    char unknown_eb0_[0x55d8-0xeb0]; int actionIndex_55d8_;
#endif

#if defined(jpn)
    char unknown_57cc_[0x5b41-0x57cc]; unsigned char combatantPlacement_5951_0_ : 2; unsigned char unknown_5b41_2_ : 6;
#else
    char unknown_55dc_[0x5951-0x55dc]; unsigned char combatantPlacement_5951_0_ : 2; unsigned char unknown_5951_2_ : 6;
#endif

};
struct BattleAction_ov000_0215440c_2;
struct BattleAction_ov000_0215440c;
struct ActionActor_ov000_02160094 { char unknown_0_[0x20]; unsigned short combatantIndex_20_; };
struct ActionTarget_ov000_021600f8 { int unknown_0_; char unknown_4_[8]; int unknown_c_; char unknown_10_[8]; unsigned char unknown_18_; char unknown_19_[2]; unsigned char unknown_1b_; };
#if defined(jpn)
struct MessageWindow_02021b84 { char unknown_0_[0x868]; int isOpen_998_; };
#else
struct MessageWindow_02021b84 { char unknown_0_[0x998]; int isOpen_998_; };
#endif

struct SoundEffectManager_02108760;
struct Struct_ov000_0216fe48;
struct Struct_ov000_0216fdf8;
struct Struct_ov000_0216fd0c;
struct Struct_ov000_0216fd38;
struct Struct_ov000_0216fd80;
extern "C" void* GetCurrentBattleAction_ov000_02160f20(void*);
extern "C" void* GetEffectManager_02057924();
extern "C" unsigned char* GetCombatantSlots_ov000_02163524(void*);
extern "C" unsigned char _ZZ21inline_ov025_021dcf14vE1s __attribute__((aligned(4)));
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern "C" void ResetBattleActionPlayback_ov025_021db6dc(Struct_ov000_021537b8*);
extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char*);
extern "C" ActionActor_ov000_02160094* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2*, int);
extern "C" ActionTarget_ov000_021600f8* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c*, int);
extern "C" void ResetBACTResources_ov025_021e88d8(char*);
extern "C" void func_ov025_021e8a40(char*, int, int);
extern "C" void func_ov025_021e8a4c(char*, int);
extern "C" void AimBattleCameraAtCombatant_ov000_0216df00(void*, int, int, int, float);
extern "C" void SetObjectsVisibleBySelector_ov000_021626a0(void*, int, int);
extern "C" void SetBattleSceneFlags_ov000_02160fa8(void*, int);
extern "C" int func_ov000_02160fd4(void*, int);
extern "C" void ClearBattleSceneFlags_ov000_02160fbc(void*, int);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" void StartBattleActionPlayback_ov025_021dbe10(Struct_ov000_021537b8*);
extern "C" void func_ov000_0216fe48(Struct_ov000_0216fe48*);
extern "C" void func_ov000_0216fdf8(Struct_ov000_0216fdf8*, int);
extern "C" void func_ov000_0216fd0c(Struct_ov000_0216fd0c*);
extern "C" MessageWindow_02021b84* GetMessageWindow_020421a0();
extern "C" void IsStringFileLoaded_ov000_0216fd38(Struct_ov000_0216fd38*);
extern "C" int GetCurrentAllocator_ov025_021e8a54(char*);
extern "C" void func_ov000_0216fd80(Struct_ov000_0216fd80*, int);
extern "C" char* GetBattleMessageString_ov000_0216fcfc(void*, int);
#if !defined(jpn)
extern "C" void StartMessage_0204500c(MessageWindow_02021b84*, char*, int, int);
#endif
extern "C" void UpdateCombatantMotions_ov025_021eedb0(char*);
extern "C" void UpdateRedirectSequence_ov025_021dcf14(Struct_ov000_021537b8*);
extern "C" void UpdateReflectSequence_ov025_021de124(Struct_ov000_021537b8*);
extern "C" void func_ov025_021e9fc4(char*);
extern "C" void func_ov025_021dc168(Struct_ov000_021537b8*);
extern "C" void PrepareActionTarget_ov025_021dc324(Struct_ov000_021537b8*);
extern "C" void func_ov025_021dc590(Struct_ov000_021537b8*);
extern "C" void StartLoadedBACTEntry_ov025_021dc694(Struct_ov000_021537b8*);
extern "C" void func_ov025_021dc880(Struct_ov000_021537b8*);
extern "C" void SeparateSidesteppingCombatants_ov025_021db458(Struct_ov000_021537b8*);
extern "C" void func_ov025_021db7f8(Struct_ov000_021537b8*);
extern "C" void SetBattleSceneState_ov000_02160d80(void*, int);
inline unsigned int inline_ov025_021db038(unsigned int arg0) { return (arg0 + 3) & ~3; }

#if defined(jpn)
extern "C" void StartMessage_0204500c(MessageWindow_02021b84*,char*,int);
#endif
// USA: UpdateBattleActionState_ov025_021db038
extern "C" ARM void UpdateBattleActionState_ov025_021db038(Struct_ov000_021537b8* battleScene) {
    Struct_ov025_021db038* actionMessages;
    Struct_ov000_02161e30* battle = battleScene->pBattle_29c_;
    void* action = GetCurrentBattleAction_ov000_02160f20(battleScene);
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    GetEffectManager_02057924();
    GetCombatantSlots_ov000_02163524(battleScene);
    _ZZ21inline_ov025_021dcf14vE1s = 0;
    actionMessages = &battleScene->actionMessages_a40_;
    if (!battleScene->isActorTargetViewActive_e78_) _ZZ21inline_ov025_021dcf14vE1s = 1;
    if (!battleScene->step_eac_) ResetBattleActionPlayback_ov025_021db6dc(battleScene);
    if (battleScene->step_eac_ == 1) {
        int actorCombatantIndex;
        ActionTarget_ov000_021600f8* target;
        ActionActor_ov000_02160094* actor;
        int messageId;
        messageId = -1;
        if (GetUnwinnableBattleKind_ov000_0215fc60((char*)battle)) {
            actor = GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, 0);
            target = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, 0);
            if (actor) {
                actorCombatantIndex = actor->combatantIndex_20_;
                if (battle->turnCount_8e20_ == 1 && actorCombatantIndex == 0xc0) {
                    ResetBACTResources_ov025_021e88d8(battleScene->bactResources_2a8_);
                    func_ov025_021e8a40(battleScene->bactResources_2a8_, (int)&battleScene->workAllocator_30_, (int)battleScene->textureArena_14c_);
                    func_ov025_021e8a4c(battleScene->bactResources_2a8_, (int)battle);
                    AimBattleCameraAtCombatant_ov000_0216df00(battleScene->battleCamera_c18_, actorCombatantIndex, 0, 0, 1.8f);
                    SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 4, 0);
                    SetObjectsVisibleBySelector_ov000_021626a0(battleScene, 0, 1);
                    SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x1000000);
                    if (GetUnwinnableBattleKind_ov000_0215fc60((char*)battle) == 1) messageId = 0x1ee;
                    else if (GetUnwinnableBattleKind_ov000_0215fc60((char*)battle) == 2) messageId = 0x211;
                }
                if (actor->combatantIndex_20_ == 0) {
                    PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 7, 0);
                    if (target) { target->unknown_0_ = 0; target->unknown_18_ = 0; target->unknown_c_ = 0; target->unknown_1b_ = 0; }
                }
            }
        }
        StartBattleActionPlayback_ov025_021dbe10(battleScene);
        if (messageId > 0) {
            func_ov000_0216fe48((Struct_ov000_0216fe48*)actionMessages);
            func_ov000_0216fdf8((Struct_ov000_0216fdf8*)actionMessages, (short)messageId);
            func_ov000_0216fd0c((Struct_ov000_0216fd0c*)actionMessages);
        }
    }
    if (func_ov000_02160fd4(battleScene, 0x1000000)) {
        GameState* messageGameState;
        char* messageFormat;
        GameObject* firstPartyMember;
        MessageWindow_02021b84* messageWindow;
        messageGameState = GameState::GetInstance();
        messageWindow = GetMessageWindow_020421a0();
        Struct_ov025_021db038* queuedActionMessages = &battleScene->actionMessages_a40_;
        if (!queuedActionMessages->isLoaded_a0_) {
            IsStringFileLoaded_ov000_0216fd38((Struct_ov000_0216fd38*)queuedActionMessages);
            if (!queuedActionMessages->isLoaded_a0_) return;
            func_ov000_0216fd80((Struct_ov000_0216fd80*)queuedActionMessages, GetCurrentAllocator_ov025_021e8a54(battleScene->bactResources_2a8_));
            firstPartyMember = GetPartyMemberBaseByIndex_0200ff1c(messageGameState, 0);
            messageFormat = 0;
            if (GetUnwinnableBattleKind_ov000_0215fc60((char*)battle) == 1) messageFormat = GetBattleMessageString_ov000_0216fcfc(queuedActionMessages, 0x1ee);
            else if (GetUnwinnableBattleKind_ov000_0215fc60((char*)battle) == 2) messageFormat = GetBattleMessageString_ov000_0216fcfc(queuedActionMessages, 0x211);
            if (!firstPartyMember || !messageFormat) return;
            char* memberName = (char*)firstPartyMember->baseStats_;
            int messageLength = strlen(messageFormat);
            messageLength += strlen(memberName);
            char* messageText = (char*)battleScene->workAllocator_30_.Allocate(inline_ov025_021db038(messageLength - 1));
            if (!messageText) return;
            sprintf(messageText, messageFormat, firstPartyMember->baseStats_);
#if defined(jpn)
            StartMessage_0204500c(messageWindow, messageText, 0);
#else
            StartMessage_0204500c(messageWindow, messageText, 0, 0xe3);
#endif

            messageWindow->isOpen_998_ = 1;
            return;
        }
        if (messageWindow->isOpen_998_) return;
        ClearBattleSceneFlags_ov000_02160fbc(battleScene, 0x1000000);
        return;
    }
    UpdateCombatantMotions_ov025_021eedb0(battleScene->combatantMotionQueue_b30_);
    UpdateRedirectSequence_ov025_021dcf14(battleScene);
    UpdateReflectSequence_ov025_021de124(battleScene);
    func_ov025_021e9fc4(battleScene->bactResources_2a8_);
    if (battleScene->combatantPlacement_5951_0_ != 1) func_ov025_021dc168(battleScene);
    if (battleScene->step_eac_ == 6) PrepareActionTarget_ov025_021dc324(battleScene);
    if (battleScene->step_eac_ == 3) func_ov025_021dc590(battleScene);
    if (battleScene->step_eac_ == 4) StartLoadedBACTEntry_ov025_021dc694(battleScene);
    if (battleScene->step_eac_ == 5) func_ov025_021dc880(battleScene);
    SeparateSidesteppingCombatants_ov025_021db458(battleScene);
    if (battleScene->actionIndex_55d8_ != battle->unknown_8e24_) return;
    func_ov025_021db7f8(battleScene);
    if (battleScene->pBattle_29c_->unknown_8e14_ == 2) SetBattleSceneState_ov000_02160d80(battleScene, 10);
    else if (battleScene->pBattle_29c_->unknown_8e14_ == 1) SetBattleSceneState_ov000_02160d80(battleScene, 9);
    else {
        SetBattleSceneState_ov000_02160d80(battleScene, 7);
        SetFlags00(gameResources, 0x800);
    }
    gameState->SetGameSpeed(0x1000);
}
