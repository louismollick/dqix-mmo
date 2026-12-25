#include "Resource/ActionDataTables.h"
#include <globaldefs.h>
#include "GameState/Field3b0.h"
#include "GameState/GameState.h"
#include "Graphics/LightingManager.h"
#include "NitroSDK/Matrix.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

#if defined(jpn)
enum { Enum_ov025_021d8c30_336 = 0x144, Enum_ov025_021d8c30_2540 = 0x968, Enum_ov025_021d8c30_2528 = 0x95c, Enum_ov025_021d8c30_2086 = 0x7a2, Enum_ov025_021d8c30_1224 = 0x444, Enum_ov025_021d8c30_1220 = 0x440, Enum_ov025_021d8c30_3768 = 0xe34, Enum_ov025_021d8c30_3752 = 0xe24, Enum_ov025_021d8c30_1232 = 0x44c, Enum_ov025_021d8c30_1226 = 0x446, Enum_ov025_021d8c30_672 = 0x21c, Enum_ov025_021d8c30_1132 = 0x3e8, Enum_ov025_021d8c30_396 = 0x180, Enum_ov025_021d8c30_3208 = 0xc04, Enum_ov025_021d8c30_14176 = 0x371c, Enum_ov025_021d8c30_28238 = 0x703e, Enum_ov025_021d8c30_28414 = 0x70ee, Enum_ov025_021d8c30_28632 = 0x71c8, Enum_ov025_021d8c30_28648 = 0x71d8, Enum_ov025_021d8c30_30532 = 0x7934, Enum_ov025_021d8c30_30533 = 0x7935, Enum_ov025_021d8c30_30534 = 0x7936, Enum_ov025_021d8c30_28636 = 0x71cc, Enum_ov025_021d8c30_28668 = 0x71ec, Enum_ov025_021d8c30_680 = 0x224, Enum_ov025_021d8c30_2192 = 0x80c, Enum_ov025_021d8c30_3096 = 0xb94, Enum_ov025_021d8c30_3640 = 0xdb4 };
#else
enum { Enum_ov025_021d8c30_336 = 0x150, Enum_ov025_021d8c30_2540 = 0x9ec, Enum_ov025_021d8c30_2528 = 0x9e0, Enum_ov025_021d8c30_2086 = 0x826, Enum_ov025_021d8c30_1224 = 0x4c8, Enum_ov025_021d8c30_1220 = 0x4c4, Enum_ov025_021d8c30_3768 = 0xeb8, Enum_ov025_021d8c30_3752 = 0xea8, Enum_ov025_021d8c30_1232 = 0x4d0, Enum_ov025_021d8c30_1226 = 0x4ca, Enum_ov025_021d8c30_672 = 0x2a0, Enum_ov025_021d8c30_1132 = 0x46c, Enum_ov025_021d8c30_396 = 0x18c, Enum_ov025_021d8c30_3208 = 0xc88, Enum_ov025_021d8c30_14176 = 0x3760, Enum_ov025_021d8c30_28238 = 0x6e4e, Enum_ov025_021d8c30_28414 = 0x6efe, Enum_ov025_021d8c30_28632 = 0x6fd8, Enum_ov025_021d8c30_28648 = 0x6fe8, Enum_ov025_021d8c30_30532 = 0x7744, Enum_ov025_021d8c30_30533 = 0x7745, Enum_ov025_021d8c30_30534 = 0x7746, Enum_ov025_021d8c30_28636 = 0x6fdc, Enum_ov025_021d8c30_28668 = 0x6ffc, Enum_ov025_021d8c30_680 = 0x2a8, Enum_ov025_021d8c30_2192 = 0x890, Enum_ov025_021d8c30_3096 = 0xc18, Enum_ov025_021d8c30_3640 = 0xe38 };
#endif

struct BattleAction_ov000_0215440c_2;
struct ActionActor_ov000_02160094 {
    char unknown_0_[0x20];
    unsigned short combatantIndex_20_;
};

struct BattleAction_ov000_0215440c;
struct ActionTarget_ov000_021600f8 {
    char unknown_0_[0xe];
    short unknown_e_[3];
    unsigned char redirectKinds_14_[3];
    unsigned char indexCount_17_;
    unsigned char unknown_18_[4];
    unsigned char unknown_1c_0_ : 7;
    unsigned char isCriticalHit_1c_7_ : 1;
};

struct ActionResult_ov000_0215feb4;

struct Struct_ov025_021d8c30 {
    unsigned long long flags_0_;
    char unknown_8_[4];
    short amount_c_;
    short currHP_e_;
    short currMP_10_;
    short maxHP_12_;
    short maxMP_14_;
    char unknown_16_[2];
    unsigned int statusFlags_18_;
    unsigned char isCriticalHit_1c_;
    unsigned char inactiveCause_1d_;
    unsigned char poisonType_1e_;
};

struct Struct_ov025_021d8c30_2 {
    char unknown_0_[0xc];
    short amount_c_;
    char unknown_e_[0x12];
    struct Struct_ov025_021d8c30_2* pNext_20_;
};

struct Struct_ov025_021d8c30_3 {
    struct Struct_ov025_021d8c30_2* pResults_0_[3];
    char unknown_c_[0xc];
    unsigned char resultCounts_18_[3];
    char unknown_1b_[5];
    struct Struct_ov025_021d8c30_3* pNext_20_;
};

struct Struct_ov025_021d8c30_4 {
    unsigned short actionId_0_;
    char unknown_2_[7];
    unsigned char targetCount_9_;
    char unknown_a_;
    unsigned char unknown_b_0_ : 3;
    unsigned char isChainEnded_b_3_ : 1;
    unsigned char unknown_b_4_ : 1;
    unsigned char chainLevel_b_5_ : 3;
    char unknown_c_[8];
    struct Struct_ov025_021d8c30_3* pFirstTarget_14_;
    char unknown_18_[0xa];
    unsigned short criticalHitMessageId_22_;
    unsigned short secondCriticalHitMessageId_24_;
};

struct Struct_ov025_021d8c30_5 {
    char unknown_0_[0x14];
    unsigned int unknown_14_0_ : 28;
    unsigned int targetScope_17_4_ : 4;
    unsigned int unknown_18_0_ : 12;
    unsigned int actionType_19_4_ : 4;
    unsigned int unknown_1a_0_ : 16;
};

struct Struct_ov025_021d8c30_6 {
    char unknown_0_[0x10];
    unsigned int unknown_10_0_ : 31;
    unsigned int unknown_13_7_ : 1;
    char unknown_14_[0x10];
    unsigned int unknown_24_0_ : 28;
    unsigned int unknown_27_4_ : 1;
    unsigned int unknown_27_5_ : 3;
};

struct Struct_ov025_021d8c30_7 {
    unsigned char unknown_0_0_ : 4;
    unsigned char idlePose_0_4_ : 4;
};

struct Struct_ov025_021d8c30_8 {
    unsigned short duration_0_;
    short amplitude_2_;
};

struct Struct_ov025_021d8c30_9 {
    void* pAction_0_;
    int entryKind_4_;
    int listOrder_8_;
    int entryIndex_c_;
    int resultIndex_10_;
    unsigned char unknown_14_;
    unsigned char unknown_15_[3];
    short redirectedTargetIndex_18_;
    short originalTargetIndex_1a_;
    int unknown_1c_;
};

struct Struct_ov025_021d8c30_10 {
    unsigned int action_0_;
    unsigned int entryKind_4_;
    unsigned int listOrder_8_;
    unsigned int entryIndex_c_;
    unsigned int resultIndex_10_;
    unsigned char unknown_14_;
    unsigned char unknown_15_[3];
    short unknown_18_;
    short unknown_1a_;
};

struct Struct_ov025_021d8c30_11 {
    unsigned int unknown_0_;
    unsigned int unknown_4_;
    unsigned int unknown_8_;
    unsigned int unknown_c_;
    unsigned int unknown_10_;
    unsigned char unknown_14_;
};

struct EffectParams_02078398_2 {
    unsigned char unknown_0_;
    unsigned char unknown_1_[0xf];
    unsigned char animationFlags_10_;
    unsigned char unknown_11_;
    short startDelay_12_;
    short parentObjectIndex_14_;
    short parentBoneIndex_16_;
    short lifetime_18_;
    short soundEffectIndex_1a_;
    short soundEffectTime_1c_;
    short unknown_1e_;
    int unknown_20_;
    int velocityY_24_;
    int velocityZ_28_;
    Vector3fix unknown_2c_;
    Vector3fix unknown_38_;
    Vector3fix unknown_44_;
};

struct SoundEffectManager_02108760;
struct Struct_0203a48c_3;
struct Struct_0203a48c_2;
struct Struct_0203a588_2;
struct Struct_02032fd0;
struct Struct_ov000_02161c0c_3;
struct Struct_02010604;
struct Struct_ov000_02176134;
struct Struct_ov000_021537b8_6;

extern "C" void* func_0202ae18(void);
extern "C" struct Struct_0203a588_2* GetBattleNumberPopups_02039e70(void);
extern "C" int GetCombatantSlots_ov000_02163524(void* battleScene);
extern "C" void* FindActionData_02079e2c(char* actionTables, int actionId);
extern "C" unsigned char GetRedirectStep_ov025_021dcc64(void* battleScene);
extern "C" ActionTarget_ov000_021600f8* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c* action, int index);
extern "C" void func_ov025_021dcc70(char* arg0, char* arg1);
extern "C" void func_ov025_021dcde8(unsigned char* arg0, struct Struct_ov025_021d8c30_11* arg1);
extern "C" ActionActor_ov000_02160094* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2* action, int index);
extern "C" struct ActionResult_ov000_0215feb4* GetActorResult_ov000_0215feb4(char* actor, int index, int listIndex);
extern "C" int GetLatestTargetCombatantIndex_ov000_0215ffa0(void* entry);
extern "C" void* GetTargetResult_ov000_0215fff4(void* target, int index, int listIndex);
extern "C" void HideChainDisplay_ov000_02182498(void* chainDisplay, int isDelayed);
extern "C" int strcmp(const char* arg0, const char* arg1);
extern "C" void QueueResultMessages_ov025_021eaf48(unsigned char* bactResources, int entryIndex, int listOrder, int result);
extern "C" void func_ov025_021ea604(unsigned char* arg0, int arg1, int arg2, int arg3);
extern "C" void UpdateCombatantStatusDisplay_ov000_02162dc4(unsigned char* battleScene, GameObject* actor, GameObject* combatant, unsigned int statusFlags,
                                    int inactiveCause, int poisonType, unsigned long long resultFlags, int isStoredResult);
extern "C" void StopCombatantSidestep_02049ae4(unsigned char* combatant);
extern "C" void SetCameraOrbitEasing_ov000_0216f1e4(void* camera, int* targetOrbit, int easingDamping, int arg3);
extern "C" void ShakeCamera_0202ea10(unsigned char* camera, int amplitude, int duration);
extern "C" void StartSlowMotion_ov000_02163440(void* battleScene, short slowMotionSpeed, unsigned short slowMotionTime, unsigned short slowMotionDelay);
extern "C" void StopSoundEffect_0205ec20(void* manager, void* handle, int fadeDuration);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState* gameState, int index);
extern "C" int InsertBattleMessage_ov025_021ed444(char* messageQueue, int messageId, int targetIndex, int messageKind, int result, short actorIndex, unsigned short waitTime);
extern "C" int QueueBattleMessage_ov025_021ed380(char* messageQueue, int messageId, int targetIndex, int messageKind, int result, short actorIndex, unsigned short waitTime);
extern "C" void* GetEffectManager_02057924(void);
extern "C" void InitEffectParams_02078484(struct EffectParams_02078398_2* params);
extern "C" void PlayEffect_02057fb4(void* effectManager, int effectId, void* params);
extern "C" int func_02085078(unsigned char* arg0);
extern "C" int func_020850a4(unsigned char* arg0);
extern "C" int HasActionResultFlag_ov000_0215fd90(void* result, int flagIndex);
extern "C" void StartShake_02032fd0(Struct_02032fd0* gameObject, short shakeOffset, unsigned short shakeTime);
extern "C" void* GetBattleScene_ov000_02160130(void);
extern "C" void* GetBattleUI_ov000_02160f08(void* battleScene);
extern "C" void* FindPartyMemberPanel_ov025_021dafd0(char* battleUI, int memberIndex);
extern "C" void SendPartyMemberPanelStats_ov000_0217616c(void* panel);
extern "C" void func_0204a00c(unsigned char* arg0, int arg1);
extern "C" void func_0203a48c(Struct_0203a48c_3*, int, Struct_0203a48c_2*, int, int, int);
extern "C" void SetCombatantOnBattlefield_02049f28(unsigned char* combatant);
extern "C" void CloneEnemyObject_02048588(unsigned char* sourceObject, unsigned char* clone);
extern "C" void StageEnemyTexturePalette_ov000_02166784(struct Struct_ov000_02161c0c_3* battleScene, unsigned char* enemyModel, unsigned char* enemy);
extern "C" void ArrangeEnemyLineup_ov000_021677fc(void* battleScene);
extern "C" int SetMotion_02033b88(struct Struct_02010604* object, int motion);
extern "C" int IsCombatantOnBattlefield_02049ee8(unsigned char* combatant);
extern "C" void ClearCombatantEffectSlot_020d7334(unsigned char* combatantSlots, int combatantIndex);
extern "C" void SetCombatantOffBattlefield_02049f3c(unsigned char* combatant);
extern "C" void func_ov000_02167434(unsigned char* arg0, int arg1);
extern "C" void SetCombatantAppearanceFlags_ov017_02191aac(char* gameResources, int isSet, int combatantIndex, unsigned char flags);
extern "C" void func_02054028(void* arg0, int arg1);
extern "C" int GetResources_0200fb8c(int* gameState);
void SetMainBrightness(GameResources* resources, int brightness, int duration);
extern "C" void PlayExtraSoundEffect_0205ebfc(void* manager, int soundEffectIndex, int handle);
extern "C" void SetChainDisplay_ov000_021823dc(unsigned char* chainDisplay, int chainLevel);
extern "C" int func_ov000_02163c0c(void* arg0, int arg1);
extern "C" void* __clear(void* arg0, int arg1);
extern "C" void SetPartyMemberPanelHP_ov000_02176134(struct Struct_ov000_02176134* panel, short hp);
extern "C" void SetPartyMemberPanelMP_ov000_02176150(struct Struct_ov000_021537b8_6* panel, short mp);
extern "C" void SetPartyMemberPanelInactiveCause_ov000_0216ff20(char* panel, unsigned char inactiveCause);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void SendPartyMemberStatusValues_ov017_021c9d2c(int memberIndex, int currHP, int maxHP, int currMP, int maxMP, int statusFlags, int keptTension, int updateDeathState, int recalculateStats);

extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern char data_ov025_021ef3d0[];
extern char data_ov025_021ef3d5[];
extern char data_ov025_021ef3e0[];
extern char data_ov025_021ef3e8[];
extern char data_ov025_021ef3ef[];
extern char data_ov025_021ef3f5[];
extern char data_ov025_021ef3fc[];
extern const int data_ov025_021eeea4[];
extern const int data_ov025_021eeebc[];

static inline int inline_ov000_02169850(int arg0) {
    return arg0 >= 0 && arg0 <= 3;
}

static inline int inline_ov000_02156cc4_2(unsigned short arg0) {
    return arg0 <= 3;
}

static inline unsigned char* inline_01ff91ac_3(ActionTarget_ov000_021600f8* arg0) {
    return arg0->redirectKinds_14_;
}

static inline int inline_ov025_021d8c30(int arg0) {
    return data_ov025_021eeea4[arg0];
}

static inline int inline_ov025_021d8c30_2(int arg0) {
    return data_ov025_021eeebc[arg0];
}

static inline fix32_t inline_ov025_021d8c30_3(fix32_t arg0, fix32_t arg1) {
    return FIX32_MULTIPLY(arg0, arg1);
}

static inline Vector3fix inline_ov025_021d8c30_4(void* arg0) {
    return *(Vector3fix*)((unsigned char*)arg0 + Enum_ov025_021d8c30_28636);
}

// USA: DisplayActionResult_ov025_021d8c30
extern "C" ARM int DisplayActionResult_ov025_021d8c30(unsigned char* battleScene, struct Struct_ov025_021d8c30_4* action, int entryKind, int listOrder,
                                        int entryIndex, int resultIndex, unsigned char isReplay) {
    ActionActor_ov000_02160094* firstActor;
    GameState* gameState;
    char* gameResources;
    unsigned char* camera;
    struct Struct_0203a48c_3* numberPopups;
    int combatantSlots;
    struct Struct_ov025_021d8c30_5* actionData;
    int isSpell;
    int returnedResult;
    int isTargetResult;
    int isDodging;
    int dodgeAnimationTime;
    int actorCombatantIndex;
    GameObject* actorCombatant;
    ActionActor_ov000_02160094* memberActor;
    int isEffectPending;
    int effectId;
    GameObject* effectCombatant;
    unsigned char criticalHitKind;
    int var19;
    int isOffBattlefield;
    int var21;
    int var22;
    int var23;
    int var24;
    GameObject* previousCombatant;
    int var26;
    int var27;
    void* currentBattleScene;
    int amount;
    unsigned char isHitSoundDone;
    int soundEffectIndex;
    unsigned char var32;
    unsigned char var33;
    unsigned char isPartyMember;
    int negatedAmount;
    void* effectManager;
    int yaw;
    int effectCombatantHalfRadius;
    int actorHeight;
    int actorHalfRadius;
    int var41;
    struct Struct_ov025_021d8c30_8* cameraShake;
    int previousIndex;
    int i;
    int targetKind;
    unsigned char effectPlacementFlags;
    bool var47;

    gameState = GameState::GetInstance();
    gameResources = (char*)GetGameResources();
    func_0202ae18();
    camera = (unsigned char*)func_020100bc(gameState);
    numberPopups = (struct Struct_0203a48c_3*)GetBattleNumberPopups_02039e70();
    combatantSlots = GetCombatantSlots_ov000_02163524(battleScene);
    actionData = (struct Struct_ov025_021d8c30_5*)FindActionData_02079e2c((char*)GetActionTables_020797dc(), *(short*)action);
    isSpell = 0;
    if (actionData != 0 && actionData->actionType_19_4_ == 2) {
        isSpell = 1;
    }

    if (entryKind == 0 && battleScene[Enum_ov025_021d8c30_28238] == 6) return 0;
    if (entryKind == 1 && battleScene[Enum_ov025_021d8c30_28238] == 4) return 0;

    *(unsigned short*)(battleScene + Enum_ov025_021d8c30_2540) = battleScene[Enum_ov025_021d8c30_2528];

    int combatantIndex = -1;
    returnedResult = 0;
    struct Struct_ov025_021d8c30* result = 0;
    ActionTarget_ov000_021600f8* target = 0;
    const char* animationName;
    int isMPDamage;

    if (isReplay == 0) {
        if (GetRedirectStep_ov025_021dcc64(battleScene) != 0) {
            ActionTarget_ov000_021600f8* deferredTarget = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, entryIndex);
            struct Struct_ov025_021d8c30_9 deferredCall;
            if (deferredTarget) {
                deferredCall.redirectedTargetIndex_18_ = deferredTarget->unknown_e_[1];
                deferredCall.originalTargetIndex_1a_ = deferredTarget->unknown_e_[0];
            }
            deferredCall.listOrder_8_ = listOrder;
            deferredCall.pAction_0_ = action;
            deferredCall.entryKind_4_ = entryKind;
            deferredCall.entryIndex_c_ = entryIndex;
            deferredCall.resultIndex_10_ = resultIndex;
            deferredCall.unknown_14_ = 1;
            func_ov025_021dcc70((char*)battleScene, (char*)&deferredCall);
            return 0;
        }
        int var55 = battleScene[Enum_ov025_021d8c30_28414];
        if (var55 > 0) {
            struct Struct_ov025_021d8c30_10 pendingCall;
            pendingCall.listOrder_8_ = listOrder;
            pendingCall.action_0_ = (unsigned int)action;
            pendingCall.entryKind_4_ = entryKind;
            pendingCall.entryIndex_c_ = entryIndex;
            pendingCall.resultIndex_10_ = resultIndex;
            pendingCall.unknown_14_ = 1;
            func_ov025_021dcde8(battleScene, (struct Struct_ov025_021d8c30_11*)&pendingCall);
            return returnedResult;
        }
    }

    isTargetResult = 0;
    if (entryKind == 0) {
        ActionActor_ov000_02160094* actor = GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, entryIndex);
        if (actor) {
            combatantIndex = actor->combatantIndex_20_;
            if (listOrder == 0) {
                returnedResult = (int)GetActorResult_ov000_0215feb4((char*)actor, resultIndex, 0);
            } else if (listOrder == 1) {
                returnedResult = (int)GetActorResult_ov000_0215feb4((char*)actor, resultIndex, 2);
            } else if (listOrder == 2) {
                returnedResult = (int)GetActorResult_ov000_0215feb4((char*)actor, resultIndex, 3);
            } else if (listOrder == 3) {
                returnedResult = (int)GetActorResult_ov000_0215feb4((char*)actor, resultIndex, 5);
            } else if (listOrder == 4) {
                returnedResult = (int)GetActorResult_ov000_0215feb4((char*)actor, resultIndex, 4);
            } else if (listOrder == 5) {
                returnedResult = (int)GetActorResult_ov000_0215feb4((char*)actor, resultIndex, 1);
            }
        }
    } else if ((unsigned int)(entryKind - 1) <= 2) {
        ActionTarget_ov000_021600f8* fetchedTarget = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, entryIndex);
        if (fetchedTarget) {
            target = fetchedTarget;
            combatantIndex = GetLatestTargetCombatantIndex_ov000_0215ffa0(fetchedTarget);
            if (listOrder == 0) {
                returnedResult = (int)GetTargetResult_ov000_0215fff4(fetchedTarget, resultIndex, 0);
            } else if (listOrder == 1) {
                returnedResult = (int)GetTargetResult_ov000_0215fff4(fetchedTarget, resultIndex, 1);
            } else if (listOrder == 2) {
                returnedResult = (int)GetTargetResult_ov000_0215fff4(fetchedTarget, resultIndex, 2);
            }
            isTargetResult = 1;
        }
    }
    if (action->isChainEnded_b_3_) {
        HideChainDisplay_ov000_02182498(battleScene + Enum_ov025_021d8c30_28668, 1);
    }

    GameObject* combatant = gameState->GetCombatantByIndex(combatantIndex);
    if (returnedResult != 0) result = (struct Struct_ov025_021d8c30*)returnedResult;
    if (combatantIndex < 0 || combatant == 0 || result == 0) {
        return returnedResult;
    }

    isDodging = 0;
    dodgeAnimationTime = 0;
    animationName = (const char*)combatant->obj3D_.activeAnimationRecord_;
    if (animationName != 0 && strcmp(animationName, data_ov025_021ef3d0) == 0) {
        isDodging = 1;
        dodgeAnimationTime = combatant->obj3D_.GetCurrentAnimationTime();
    }

    firstActor = GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, 0);
    actorCombatantIndex = -1;
    actorCombatant = 0;
    memberActor = 0;
    if (firstActor) {
        actorCombatantIndex = firstActor->combatantIndex_20_;
        actorCombatant = gameState->GetCombatantByIndex(actorCombatantIndex);
        memberActor = firstActor;
    }

    cameraShake = (struct Struct_ov025_021d8c30_8*)(battleScene + Enum_ov025_021d8c30_2086);
    isEffectPending = 0;
    soundEffectIndex = *(short*)(battleScene + Enum_ov025_021d8c30_1224);
    effectCombatant = combatant;
    effectId = *(unsigned short*)(battleScene + Enum_ov025_021d8c30_1220);
    var19 = criticalHitKind = isEffectPending;
    if (target != 0 && (target->redirectKinds_14_[1] == 8 || target->redirectKinds_14_[1] == 7 || target->redirectKinds_14_[1] == 6) && target->redirectKinds_14_[2] == 3) {
        effectId = 1;
        soundEffectIndex = 0x1e;
        var19 = effectId;
    }

    if (entryKind == 0) {
        QueueResultMessages_ov025_021eaf48(battleScene + Enum_ov025_021d8c30_680, entryIndex, listOrder, returnedResult);
    } else if (entryKind == 1) {
        func_ov025_021ea604(battleScene + Enum_ov025_021d8c30_680, entryIndex, listOrder, returnedResult);
    } else if (entryKind == 3) {
        func_ov025_021ea604(battleScene + Enum_ov025_021d8c30_680, entryIndex, listOrder, returnedResult);
    }
    if (entryKind != 2) {
        UpdateCombatantStatusDisplay_ov000_02162dc4(battleScene, actorCombatant, combatant, result->statusFlags_18_, result->inactiveCause_1d_, result->poisonType_1e_, result->flags_0_, 0);
    }
    if (combatant) {
        StopCombatantSidestep_02049ae4((unsigned char*)combatant);
    }

    isOffBattlefield = 0;
    var21 = 0;
    var22 = 0;
    effectPlacementFlags = 0;
    var23 = 0;
    var24 = 0;
    targetKind = entryKind - 1;

    if ((unsigned int)targetKind <= 1) {
        for (i = 1; i < target->indexCount_17_; i++) {
            previousIndex = i - 1;
            int previousCombatantIndex = target->unknown_e_[previousIndex];
            previousCombatant = gameState->GetCombatantByIndex(previousCombatantIndex);
            if (previousCombatant == 0) continue;

            if (target->redirectKinds_14_[i] == 3 && entryKind == 2) {
                Vector3fix orbit = *(Vector3fix*)(battleScene + Enum_ov025_021d8c30_3208);
                fix32_t ratio = fix32_Divide(0x6000, orbit.z);
                orbit.y = FIX32_MULTIPLY(orbit.y, ratio);
                orbit.z = 0x7000;
                SetCameraOrbitEasing_ov000_0216f1e4(battleScene + Enum_ov025_021d8c30_3096, &orbit.x, 0xb33, 0);
                ShakeCamera_0202ea10(battleScene + Enum_ov025_021d8c30_3096, 0xcc, 0x3e8);
                if (entryKind != 2) {
                    StartSlowMotion_ov000_02163440(battleScene, 0x199, 0x258, 0x32);
                }
                if (battleScene[Enum_ov025_021d8c30_28632]) {
                    StopSoundEffect_0205ec20(&gSoundEffectManager_02108760, 0, 0);
                }
                PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 0x44, 0);
                var24 = 1;
                soundEffectIndex = -1;
                if (!previousCombatant->obj3D_.MaybeSetRegularAnimation(data_ov025_021ef3d5, 9)) {
                    previousCombatant->obj3D_.MaybeSetRegularAnimation(data_ov025_021ef3e0, 9);
                }
                isDodging = 0;
                if (!inline_ov000_02169850(previousCombatantIndex)) {
                    GameObject* previousEnemy = GetEnemyByIndex_0200fea4(gameState, previousCombatantIndex);
                    if (previousEnemy && previousEnemy->obj3D_.unknown_2_ == 0xf4) {
                        effectCombatant = previousCombatant;
                        isEffectPending = 1;
                        effectId = 0x1a;
                        effectPlacementFlags |= 3;
                    }
                } else {
                    effectCombatant = previousCombatant;
                    isEffectPending = 1;
                    effectId = 0x22;
                }
                if ((target->redirectKinds_14_[previousIndex] == 8 || target->redirectKinds_14_[previousIndex] == 7 || target->redirectKinds_14_[previousIndex] == 6) && entryKind != 2) continue;
                if (battleScene[Enum_ov025_021d8c30_30532] == previousCombatantIndex) continue;
                InsertBattleMessage_ov025_021ed444((char*)(battleScene + Enum_ov025_021d8c30_2192), 0x1b8, previousCombatantIndex, 0, 0, -1, 0);
                battleScene[Enum_ov025_021d8c30_30532] = previousCombatantIndex;
            } else if (target->redirectKinds_14_[i] == 1 || target->redirectKinds_14_[i] == 2) {
                if (entryKind != 2) continue;
                isEffectPending = 1;
                effectId = 0xe;
                effectCombatant = previousCombatant;
                var26 = 0;
                if (target->redirectKinds_14_[i] == 2) var26 = 1;
                if (var26) effectId = 0x20;
                void* linkEffectManager = GetEffectManager_02057924();
                struct EffectParams_02078398_2 params;
                InitEffectParams_02078484(&params);
                Vector3fix effectPosition;
                Vector3fix previousPosition = previousCombatant->obj3D_.position_;
                effectPosition.x = 0;
                effectPosition.y = previousPosition.y + (previousCombatant->obj3D_.GetHeight() >> 1);
                effectPosition.z = previousCombatant->obj3D_.GetRadius() >> 1;
                params.unknown_2c_ = effectPosition;
                params.parentObjectIndex_14_ = previousCombatant->obj3D_.unknown_4_;
                PlayEffect_02057fb4(linkEffectManager, effectId, &params);
                int messageId;
                if (var26) {
                    messageId = inline_ov000_02169850(previousCombatantIndex) ? 0x28 : 0x29;
                } else {
                    messageId = inline_ov000_02169850(previousCombatantIndex) ? 0xa9 : 0xaa;
                }
                InsertBattleMessage_ov025_021ed444((char*)(battleScene + Enum_ov025_021d8c30_2192), messageId, previousCombatantIndex, 0, 0, -1, 0);
            } else if (target->redirectKinds_14_[i] == 8 || target->redirectKinds_14_[i] == 7 || target->redirectKinds_14_[i] == 6) {
                var21 = 1;
                if (target->redirectKinds_14_[2] == 1 || target->redirectKinds_14_[2] == 2) continue;
                var27 = 0;
                if (memberActor && inline_ov000_02156cc4_2(memberActor->combatantIndex_20_)) {
                    GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberActor->combatantIndex_20_);
                    if (partyMember && (func_02085078(*(unsigned char**)((unsigned char*)partyMember + Enum_ov025_021d8c30_336)) ||
                                 func_020850a4(*(unsigned char**)((unsigned char*)partyMember + Enum_ov025_021d8c30_336)))) {
                        if (actionData && actionData->targetScope_17_4_ != 2) var27 = 1;
                    }
                }
                if (!var27) {
                    if (actionData == 0) continue;
                    if (actionData->targetScope_17_4_ != 3 && actionData->targetScope_17_4_ != 4) continue;
                }
                if (battleScene[Enum_ov025_021d8c30_30533] == target->unknown_e_[i] && battleScene[Enum_ov025_021d8c30_30534] == target->unknown_e_[previousIndex]) continue;
                int messageId = 0x7f;
                int isPreviousPartyMember = 0;
                if (target->unknown_e_[previousIndex] >= 0 && target->unknown_e_[previousIndex] <= 3) isPreviousPartyMember = 1;
                if (isPreviousPartyMember) messageId = 0x7e;
                entryIndex = i - 1;
                InsertBattleMessage_ov025_021ed444((char*)(battleScene + Enum_ov025_021d8c30_2192), messageId, target->unknown_e_[previousIndex], 0, 0, target->unknown_e_[i], 0);
                battleScene[Enum_ov025_021d8c30_30533] = target->unknown_e_[i];
                battleScene[Enum_ov025_021d8c30_30534] = target->unknown_e_[entryIndex];
            } else if (target->redirectKinds_14_[i] == 0xa) {
                if (battleScene[Enum_ov025_021d8c30_30532] == previousCombatantIndex) continue;
                InsertBattleMessage_ov025_021ed444((char*)(battleScene + Enum_ov025_021d8c30_2192), 0x143, previousCombatantIndex, 0, 0, -1, 0);
                battleScene[Enum_ov025_021d8c30_30532] = previousCombatantIndex;
            } else if (target->redirectKinds_14_[i] == 4 || target->redirectKinds_14_[i] == 5) {
                if (battleScene[Enum_ov025_021d8c30_30532] == previousCombatantIndex) continue;
                if (battleScene[Enum_ov025_021d8c30_28632]) {
                    StopSoundEffect_0205ec20(&gSoundEffectManager_02108760, 0, 0);
                }
                PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 0x44, 0);
                InsertBattleMessage_ov025_021ed444((char*)(battleScene + Enum_ov025_021d8c30_2192), 0x142, previousCombatantIndex, 0, 0, -1, 0);
                battleScene[Enum_ov025_021d8c30_30532] = previousCombatantIndex;
                if (inline_ov000_02169850(previousCombatantIndex)) {
                    effectCombatant = previousCombatant;
                    isEffectPending = 1;
                    effectId = 0x23;
                } else {
                    GameObject* previousEnemy = GetEnemyByIndex_0200fea4(gameState, previousCombatantIndex);
                    if (previousEnemy && (previousEnemy->obj3D_.unknown_2_ == 0x3c || previousEnemy->obj3D_.unknown_2_ == 0x3d)) {
                        previousCombatant->obj3D_.MaybeSetRegularAnimation(data_ov025_021ef3e8, 0x19);
                    }
                    effectCombatant = previousCombatant;
                    isEffectPending = 1;
                    effectId = 0x23;
                }
            }
        }
    }

    if (entryKind == 2) {
        if (effectId == 0x22 || effectId == 0x1a || effectId == 0x21 || effectId == 0x23) {
            void* earlyReturnEffectManager = GetEffectManager_02057924();
            struct EffectParams_02078398_2 params;
            InitEffectParams_02078484(&params);
            Vector3fix effectPosition;
            effectPosition.x = 0;
            effectPosition.y = effectCombatant->obj3D_.position_.y + (effectCombatant->obj3D_.GetHeight() >> 1);
            effectPosition.z = effectCombatant->obj3D_.GetRadius();
            params.parentObjectIndex_14_ = effectCombatant->obj3D_.unknown_4_;
            if (effectPlacementFlags & 2) {
                effectPosition.z = 0;
                effectPosition.y = 0;
                effectPosition.x = 0;
            }
            if (effectId == 0x21 || effectId == 0x23) effectPosition.z = 0xb33;
            params.unknown_2c_ = effectPosition;
            PlayEffect_02057fb4(earlyReturnEffectManager, effectId, &params);
        }
        if (action->criticalHitMessageId_22_) {
            InsertBattleMessage_ov025_021ed444((char*)(battleScene + Enum_ov025_021d8c30_2192), action->criticalHitMessageId_22_, -1, 0, 0, -1, 0);
            action->criticalHitMessageId_22_ = 0;
        }
        if (action->secondCriticalHitMessageId_24_) {
            if (effectId == 0xe) {
                if (target->isCriticalHit_1c_7_) {
                    short reflectingCombatantIndex = -1;
                    for (int i = 1; i < target->indexCount_17_; i++) {
                        if (target->redirectKinds_14_[i] == 1) {
                            reflectingCombatantIndex = target->unknown_e_[i - 1];
                            break;
                        }
                    }
                    QueueBattleMessage_ov025_021ed380((char*)(battleScene + Enum_ov025_021d8c30_2192), action->secondCriticalHitMessageId_24_, -1, 0, 0, reflectingCombatantIndex, 0);
                }
            } else {
                QueueBattleMessage_ov025_021ed380((char*)(battleScene + Enum_ov025_021d8c30_2192), action->secondCriticalHitMessageId_24_, -1, 0, 0, -1, 0);
                action->secondCriticalHitMessageId_24_ = 0;
            }
        }
        return returnedResult;
    }

    if (result->isCriticalHit_1c_) {
        if (!isSpell) {
            effectId = 3;
            criticalHitKind = 1;
            int var78 = 0;
            if (!inline_ov000_02169850(actorCombatantIndex)) {
                var78 = 1;
                effectId = 1;
            }
            if (target->redirectKinds_14_[1] == 3 || target->redirectKinds_14_[1] == 4 || target->redirectKinds_14_[1] == 5) {
                int isFirstTargetPartyMember = 0;
                if (target->unknown_e_[0] >= 0 && target->unknown_e_[0] <= 3) isFirstTargetPartyMember = 1;
                if (!isFirstTargetPartyMember) {
                    var78 = 1;
                } else {
                    var78 = 0;
                    effectId = 3;
                    criticalHitKind = 1;
                }
            } else if (target->redirectKinds_14_[2] == 3) {
                var78 = 0;
                effectId = 3;
                criticalHitKind = 1;
            }
            if (var78) {
                if (action->actionId_0_ == 0xf4 || action->actionId_0_ == 0xf5 || action->actionId_0_ == 0x48 || action->actionId_0_ == 0x70) {
                    effectId = 0x24;
                    criticalHitKind = 2;
                }
            }
        }
        var23 = 1;
    }

    if (HasActionResultFlag_ov000_0215fd90(result, 0xc)) {
        if (action->actionId_0_ != 0x150) {
            isEffectPending = 1;
            effectId = 0x19;
            effectPlacementFlags |= 3;
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 0x3b, 0);
        }
    } else if (HasActionResultFlag_ov000_0215fd90(result, 9) || HasActionResultFlag_ov000_0215fd90(result, 0xa)) {
        if (HasActionResultFlag_ov000_0215fd90(result, 9)) {
            int totalAmount = 0;
            struct Struct_ov025_021d8c30_3* scannedTarget = action->pFirstTarget_14_;
            for (int i = 0; i < action->targetCount_9_; i++) {
                if (scannedTarget == 0) break;
                for (int j = 0; j < 3; j++) {
                    struct Struct_ov025_021d8c30_2* scannedResult = scannedTarget->pResults_0_[j];
                    if (scannedResult == 0) continue;
                    for (int k = 0; k < scannedTarget->resultCounts_18_[j]; k++) {
                        if (scannedResult == 0) break;
                        short scannedAmount = scannedResult->amount_c_;
                        scannedResult = scannedResult->pNext_20_;
                        if (scannedAmount > 0) totalAmount += scannedAmount;
                    }
                }
                scannedTarget = scannedTarget->pNext_20_;
            }
            if (totalAmount == 0) {
                StartShake_02032fd0((struct Struct_02032fd0*)combatant, 0x800, 0x1f4);
            }
        }
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 0x3a, 0);
    } else if (HasActionResultFlag_ov000_0215fd90(result, 6)) {
        if (action->actionId_0_ != 0x1df) {
            isEffectPending = 1;
            effectId = 0x1c;
        }
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 0x39, 0);
        combatant->obj3D_.MaybeSetRegularAnimation(data_ov025_021ef3ef, 0x10);
        isDodging = 0;
        var23 = 1;
    } else if (HasActionResultFlag_ov000_0215fd90(result, 4) || HasActionResultFlag_ov000_0215fd90(result, 5) || HasActionResultFlag_ov000_0215fd90(result, 0x26)) {
        if (!HasActionResultFlag_ov000_0215fd90(result, 0xd)) {
            if (inline_ov000_02169850(combatantIndex)) {
                PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 0x36, 0);
            } else {
                PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 0x37, 0);
            }
            if (HasActionResultFlag_ov000_0215fd90(result, 5)) {
                if (!isDodging) {
                    combatant->obj3D_.MaybeSetRegularAnimation(data_ov025_021ef3d0, 1);
                }
            } else {
                StartShake_02032fd0((struct Struct_02032fd0*)combatant, 0xcc, 0x12c);
            }
        }
    }

    if (HasActionResultFlag_ov000_0215fd90(result, 0x2b)) {
        combatant->obj3D_.MaybeSetRegularAnimation(data_ov025_021ef3f5, 1);
    }

    currentBattleScene = GetBattleScene_ov000_02160130();
    void* battleUI = 0;
    void* panel = 0;
    if (currentBattleScene) battleUI = GetBattleUI_ov000_02160f08(currentBattleScene);
    if (battleUI) panel = FindPartyMemberPanel_ov025_021dafd0((char*)battleUI, combatantIndex);
    if (HasActionResultFlag_ov000_0215fd90(result, 0x2d) && panel) {
        *(unsigned int*)((unsigned char*)panel + 0x28) &= ~0x100;
        SendPartyMemberPanelStats_ov000_0217616c(panel);
    }
    if (HasActionResultFlag_ov000_0215fd90(result, 0x27)) {
        func_0204a00c((unsigned char*)combatant, (int)result);
    }
    if ((result->statusFlags_18_ & 0x80000) && result->inactiveCause_1d_ == 0xa) {
        func_0204a00c((unsigned char*)combatant, (int)result);
    }
    if (HasActionResultFlag_ov000_0215fd90(result, 0x23) || HasActionResultFlag_ov000_0215fd90(result, 7)) {
        int popupNumber = 0;
        if (HasActionResultFlag_ov000_0215fd90(result, 7)) {
            popupNumber = 0x64;
        } else if (result->amount_c_ == 1) {
            popupNumber = 5;
        } else if (result->amount_c_ == 2) {
            popupNumber = 0x14;
        } else if (result->amount_c_ == 3) {
            popupNumber = 0x32;
        }
        Vector3fix popupPosition = combatant->obj3D_.position_;
        popupPosition.y += combatant->obj3D_.GetHeight();
        func_0203a48c(numberPopups, popupNumber, (Struct_0203a48c_2*)&popupPosition, 4, 0, 0);
    }

    if (HasActionResultFlag_ov000_0215fd90(result, 3)) {
        SetCombatantOnBattlefield_02049f28((unsigned char*)combatant);
        combatant->obj3D_.MakeVisible();
        combatant->obj3D_.SetInheritedAlpha(0x1f);
        if (combatant->obj3D_.unknown_0_ & 0x100) {
            *(unsigned int*)((unsigned char*)combatant + Enum_ov025_021d8c30_396) &= ~1;
        } else {
            unsigned char* matchingMonsterTemplate = 0;
            for (int i = 0; i < 4; i++) {
                unsigned char* monsterTemplate = ((unsigned char**)(battleScene + Enum_ov025_021d8c30_3768))[i];
                if (monsterTemplate && *(short*)(monsterTemplate + 2) == combatant->obj3D_.unknown_2_) {
                    matchingMonsterTemplate = monsterTemplate;
                    break;
                }
            }
            if (matchingMonsterTemplate) {
                if (combatant->obj3D_.pModel_ == 0) {
                    CloneEnemyObject_02048588(matchingMonsterTemplate, (unsigned char*)combatant);
                }
                StageEnemyTexturePalette_ov000_02166784((struct Struct_ov000_02161c0c_3*)battleScene, matchingMonsterTemplate, (unsigned char*)combatant);
                ArrangeEnemyLineup_ov000_021677fc(battleScene);
            }
        }
        SetMotion_02033b88((struct Struct_02010604*)combatant, 0);
        combatant->obj3D_.SkipAnimationTransition();
    } else if (HasActionResultFlag_ov000_0215fd90(result, 0xd)) {
        if (IsCombatantOnBattlefield_02049ee8((unsigned char*)combatant)) {
            SetMotion_02033b88((struct Struct_02010604*)combatant, 4);
        }
        ClearCombatantEffectSlot_020d7334((unsigned char*)combatantSlots, combatantIndex);
        SetCombatantOffBattlefield_02049f3c((unsigned char*)combatant);
        func_ov000_02167434(battleScene, combatant->obj3D_.GetTexturePaletteOffset());
        SetCombatantAppearanceFlags_ov017_02191aac(gameResources, 0, combatantIndex, 2);
        SetCombatantAppearanceFlags_ov017_02191aac(gameResources, 0, combatantIndex, 4);
        if (!isSpell && entryKind != 0) {
            LightingManager::GetInstance()->BeginFade(0x800, 0x12c);
            StartSlowMotion_ov000_02163440(battleScene, 0x199, 0x258, 0x96);
            isEffectPending = 1;
            effectId = 0x1b;
            effectPlacementFlags |= 1;
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 0x42, 0);
        }
        isOffBattlefield = 1;
    } else if (HasActionResultFlag_ov000_0215fd90(result, 0x24)) {
        combatant->obj3D_.MaybeSetRegularAnimation(data_ov025_021ef3fc, 0);
        combatant->obj3D_.TransitionInheritedAlpha(0, 0x1f4);
        func_ov000_02167434(battleScene, combatant->obj3D_.GetTexturePaletteOffset());
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 9, 0);
    }

    if (var23) {
        if (!var21 && (*(int*)(battleScene + Enum_ov025_021d8c30_3752) != 8 || *(int*)(battleScene + Enum_ov025_021d8c30_1232) == 0) &&
            (action->actionId_0_ == 1 || action->actionId_0_ == 2)) {
            LightingManager::GetInstance()->BeginFade(0x800, 0x12c);
            Vector3fix orbit = *(Vector3fix*)(battleScene + Enum_ov025_021d8c30_3208);
            orbit.z = FIX32_MULTIPLY(orbit.z, 0xe66);
            SetCameraOrbitEasing_ov000_0216f1e4(battleScene + Enum_ov025_021d8c30_3096, &orbit.x, 0xccc, 0);
            ShakeCamera_0202ea10(battleScene + Enum_ov025_021d8c30_3096, 0xcc, 0x3e8);
        }
        if (!((unsigned char*)func_020100bc(gameState) == battleScene + Enum_ov025_021d8c30_3096 && battleScene[Enum_ov025_021d8c30_3640] == 2) &&
            *(int*)(battleScene + Enum_ov025_021d8c30_1232) == 0) {
            StartSlowMotion_ov000_02163440(battleScene, 0x199, 0x2bc, 0x96);
        }
    }

    if ((unsigned int)targetKind <= 2 && action->criticalHitMessageId_22_) {
        InsertBattleMessage_ov025_021ed444((char*)(battleScene + Enum_ov025_021d8c30_2192), action->criticalHitMessageId_22_, -1, 0, 0, -1, 0);
        action->criticalHitMessageId_22_ = 0;
    }
    if (HasActionResultFlag_ov000_0215fd90(result, 8)) {
        SetCombatantAppearanceFlags_ov017_02191aac(gameResources, 0, combatant->obj3D_.unknown_4_, 4);
        if (!isTargetResult) var22 = 1;
    }
    if (HasActionResultFlag_ov000_0215fd90(result, 0x2c)) {
        SetCombatantAppearanceFlags_ov017_02191aac(gameResources, 1, combatant->obj3D_.unknown_4_, 2);
    }
    if (HasActionResultFlag_ov000_0215fd90(result, 0x28)) {
        SetCombatantAppearanceFlags_ov017_02191aac(gameResources, 0, combatant->obj3D_.unknown_4_, 2);
    }

    isMPDamage = 0;
    if ((action->actionId_0_ == 1 || action->actionId_0_ == 2 || action->actionId_0_ == 0xdb) && HasActionResultFlag_ov000_0215fd90(result, 0x2a)) {
        isMPDamage = 1;
    }

    if (HasActionResultFlag_ov000_0215fd90(result, 1) && !HasActionResultFlag_ov000_0215fd90(result, 0x29)) {
        amount = result->amount_c_;
        if (HasActionResultFlag_ov000_0215fd90(result, 2)) {
            SetMotion_02033b88((struct Struct_02010604*)combatant, 4);
            ClearCombatantEffectSlot_020d7334((unsigned char*)combatantSlots, combatantIndex);
            SetCombatantOffBattlefield_02049f3c((unsigned char*)combatant);
            func_ov000_02167434(battleScene, combatant->obj3D_.GetTexturePaletteOffset());
            SetCombatantAppearanceFlags_ov017_02191aac(gameResources, 0, combatantIndex, 2);
            SetCombatantAppearanceFlags_ov017_02191aac(gameResources, 0, combatantIndex, 4);
            isOffBattlefield = 1;
        } else {
            GameState* gameStateForEnemy = GameState::GetInstance();
            if (combatant->obj3D_.unknown_0_ & 0x400) {
                GameObject* enemy = GetEnemyByIndex_0200fea4(gameStateForEnemy, combatant->obj3D_.unknown_4_);
                unsigned char* monsterData;
                if (enemy && (monsterData = *(unsigned char**)((unsigned char*)enemy + 0x144)) != 0) {
                    short monsterId = *(short*)(monsterData + 8);
                    if (monsterId == 0x2d || monsterId == 0x2e || monsterId == 0x2f || monsterId == 0x11b) goto skipFlash;
                }
            }
            if (combatant->obj3D_.unknown_0_ & 0x100) {
                func_02054028(combatant, 0x64);
            } else {
                combatant->obj3D_.SetNoTextureTimer(2);
            }
        skipFlash:
            if (((struct Struct_ov025_021d8c30_7*)((unsigned char*)combatant + 0xc1))->idlePose_0_4_ != 1 && !isDodging &&
                IsCombatantOnBattlefield_02049ee8((unsigned char*)combatant)) {
                combatant->obj3D_.MaybeSetRegularAnimation(data_ov025_021ef3f5, 9);
            }
        }

        isHitSoundDone = 0;
        var32 = 0;
        var33 = isHitSoundDone;
        isPartyMember = inline_ov000_02169850(combatantIndex);
        if (!isPartyMember) {
            GameObject* enemy = GetEnemyByIndex_0200fea4(gameState, combatantIndex);
            struct Struct_ov025_021d8c30_6* enemyRecord;
            if (enemy && (enemyRecord = *(struct Struct_ov025_021d8c30_6**)((unsigned char*)enemy + 0x148)) != 0) {
                var32 = enemyRecord->unknown_27_4_;
                var33 = enemyRecord->unknown_13_7_;
            }
            if (var32) {
                if (isOffBattlefield) {
                    soundEffectIndex = 0x25;
                    GameResources* resources = (GameResources*)GetResources_0200fb8c((int*)gameState);
                    if (resources) {
                        SetMainBrightness(resources, 0x10, 0);
                        SetMainBrightness(resources, 0, 0x1e);
                        StartSlowMotion_ov000_02163440(battleScene, 0x199, 0x3e8, 0x96);
                    }
                } else if (soundEffectIndex >= 0) {
                    soundEffectIndex = 0x24;
                }
            }
        }
        if (soundEffectIndex >= 0) {
            if (soundEffectIndex != 0x25) {
                if (var22) {
                    if (isPartyMember) {
                        soundEffectIndex = 0x27;
                    } else {
                        soundEffectIndex = 0x26;
                    }
                } else if (isPartyMember) {
                    if (soundEffectIndex < 0x3c || soundEffectIndex > 0x41) soundEffectIndex = 0x1f;
                } else if (var33 && !var32) {
                    if (soundEffectIndex < 0x3c || soundEffectIndex > 0x41) soundEffectIndex = 0x20;
                }
                if (result->isCriticalHit_1c_) {
                    if (target && (target->redirectKinds_14_[1] == 3 || target->redirectKinds_14_[1] == 4 || target->redirectKinds_14_[1] == 5)) {
                        int isFirstTargetPartyMember = 0;
                        if (target->unknown_e_[0] >= 0 && target->unknown_e_[0] <= 3) isFirstTargetPartyMember = 1;
                        if (!isFirstTargetPartyMember && effectId == 1) soundEffectIndex = 0x1f;
                    }
                    if (criticalHitKind == 1) {
                        soundEffectIndex = 0x26;
                    } else if (criticalHitKind == 2) {
                        soundEffectIndex = 0x27;
                    }
                }
            }
            if (!var24) {
                if (!isMPDamage) {
                    PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, soundEffectIndex, 0);
                }
                isHitSoundDone = 1;
            }
        }
        if (!isHitSoundDone && (criticalHitKind == 1 || criticalHitKind == 2)) {
            int criticalHitSoundEffectIndex = 0x26;
            if (criticalHitKind == 2) criticalHitSoundEffectIndex = 0x27;
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, criticalHitSoundEffectIndex, 0);
        } else if (*(short*)(battleScene + Enum_ov025_021d8c30_1226) >= 0 && !var19) {
            PlayExtraSoundEffect_0205ebfc(&gSoundEffectManager_02108760, *(short*)(battleScene + Enum_ov025_021d8c30_1226), 0);
        }
        if (cameraShake->duration_0_) {
            if (!isMPDamage) {
                ShakeCamera_0202ea10(camera, cameraShake->amplitude_2_, cameraShake->duration_0_);
            }
        } else if (result->isCriticalHit_1c_) {
            ShakeCamera_0202ea10(camera, 0x333, 0x1f4);
        }
        Vector3fix popupPosition = combatant->obj3D_.position_;
        popupPosition.y += combatant->obj3D_.GetHeight();
        int isMPDamagePopup = 0;
        if (HasActionResultFlag_ov000_0215fd90(result, 0x2a)) isMPDamagePopup = 1;
        func_0203a48c(numberPopups, amount, (Struct_0203a48c_2*)&popupPosition, isMPDamagePopup, inline_ov025_021d8c30(resultIndex), inline_ov025_021d8c30_2(resultIndex));
        if (!action->unknown_b_4_ && battleScene[Enum_ov025_021d8c30_28238] != 4) {
            SetChainDisplay_ov000_021823dc(battleScene + Enum_ov025_021d8c30_28668, action->chainLevel_b_5_);
            action->unknown_b_4_ = 1;
        }
        isEffectPending = 1;
    }

    if (HasActionResultFlag_ov000_0215fd90(result, 0x25) || HasActionResultFlag_ov000_0215fd90(result, 0x22)) {
        int popupStyle = 2;
        if (HasActionResultFlag_ov000_0215fd90(result, 0x22)) popupStyle = 3;
        negatedAmount = -result->amount_c_;
        Vector3fix popupPosition = combatant->obj3D_.position_;
        if (entryKind == 0) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 0x65, 0);
        }
        popupPosition.y += combatant->obj3D_.GetHeight();
        func_0203a48c(numberPopups, negatedAmount, (Struct_0203a48c_2*)&popupPosition, popupStyle, 0, 0);
    }

    if (isEffectPending && actorCombatant && effectId > 0) {
        if (result->flags_0_ == 1 && entryKind == 2 && combatant == actorCombatant) effectPlacementFlags |= 1;
        effectManager = GetEffectManager_02057924();
        struct EffectParams_02078398_2 params;
        InitEffectParams_02078484(&params);
        if (entryKind == 3) {
            for (int i = 1; i < target->indexCount_17_; i++) {
                if (target->redirectKinds_14_[i] == 3) actorCombatant = gameState->GetCombatantByIndex(target->unknown_e_[i - 1]);
            }
        }
        Vector3fix effectPosition;
        Vector3fix direction;
        Vector3fix actorPosition = actorCombatant->obj3D_.position_;
        Vector3fix effectCombatantPosition = effectCombatant->obj3D_.position_;
        yaw = effectCombatant->obj3D_.rotation_.y;
        int var114;
        if (battleScene[Enum_ov025_021d8c30_3640] == 1 || battleScene[Enum_ov025_021d8c30_3640] == 2) {
            var114 = 1;
        } else {
            var114 = 0;
        }
        var47 = var114 | !actorCombatant->obj3D_.IsVisible();
        effectCombatantHalfRadius = effectCombatant->obj3D_.GetRadius() >> 1;
        int effectCombatantHeight = effectCombatant->obj3D_.GetHeight();
        actorHeight = actorCombatant->obj3D_.GetHeight();
        actorHalfRadius = actorCombatant->obj3D_.GetRadius() >> 1;
        int distance = Vector3fix_Distance(&actorPosition, &effectCombatantPosition);
        if (var47) {
            fix32_t cosine = fix32cos(yaw);
            fix32_t sine = fix32sin(yaw);
            Matrix3x3 rotation;
            Mat3x3_WriteRotationY(&rotation, sine, cosine);
            direction.x = 0;
            direction.y = 0;
            direction.z = 0x1000;
            Mat3x3_ApplyToVector(&direction, &rotation, &direction);
            Vector3fixMultiplyScalar(&direction, effectCombatantHalfRadius, &direction);
            Vector3fix effectBasePosition = effectCombatant->obj3D_.position_;
            Vector3fix_Add(&effectBasePosition, &direction, &effectPosition);
        } else {
            int isClose = 0;
            actorPosition.y = 0;
            effectCombatantPosition.y = 0;
            if (inline_ov000_02169850(actorCombatantIndex)) {
                if (distance < effectCombatantHalfRadius) isClose = 1;
            }
            if (!isClose) {
                Vector3fix_Subtract(&actorPosition, &effectCombatantPosition, &direction);
                Vector3fix_Normalize(&direction, &direction);
                Vector3fixMultiplyScalar(&direction, effectCombatantHalfRadius, &direction);
                Vector3fix effectBasePosition = effectCombatant->obj3D_.position_;
                Vector3fix_Add(&effectBasePosition, &direction, &effectPosition);
            } else {
                Vector3fix_Subtract(&effectCombatantPosition, &actorPosition, &direction);
                Vector3fix_Normalize(&direction, &direction);
                Vector3fixMultiplyScalar(&direction, actorHalfRadius + 0x4cc, &direction);
                Vector3fix actorBasePosition = actorCombatant->obj3D_.position_;
                Vector3fix_Add(&actorBasePosition, &direction, &effectPosition);
            }
        }

        var41 = 0;
        if (inline_ov000_02169850(combatantIndex)) {
            int heightOffset = inline_ov025_021d8c30_3(effectCombatantHeight, 0x999);
            effectPosition.y += heightOffset;
        } else if (*((unsigned char*)currentBattleScene + Enum_ov025_021d8c30_28648) == 0) {
            if (effectId == 0x1c) {
                int heightOffset = inline_ov025_021d8c30_3(effectCombatantHeight, 0x999);
                effectPosition.y += heightOffset;
            } else {
                effectPosition.y += (actorHeight + effectCombatantHeight) >> 2;
                if (func_ov000_02163c0c(battleScene, combatantIndex)) {
                    var41 = 1;
                    effectPosition.y += 0x800;
                }
            }
        } else {
            Vector3fix effectOffset = inline_ov025_021d8c30_4(currentBattleScene);
            effectPosition.x += effectOffset.x;
            effectPosition.y = effectOffset.y;
            effectPosition.z += effectOffset.z;
            Vector3fix zero;
            __clear(&zero, sizeof(zero));
            *(Vector3fix*)(battleScene + Enum_ov025_021d8c30_28636) = zero;
            battleScene[Enum_ov025_021d8c30_28648] = 0;
        }
        if (0.8f * actorHeight < effectPosition.y && !var41) {
            effectPosition.y = 0.8f * actorHeight;
        }
        if (effectPlacementFlags & 1) {
            effectPosition.x = 0;
            effectPosition.z = effectCombatant->obj3D_.GetRadius() >> 1;
            params.parentObjectIndex_14_ = effectCombatant->obj3D_.unknown_4_;
        } else {
            params.unknown_38_ = effectCombatant->obj3D_.rotation_;
            params.unknown_44_ = actorCombatant->obj3D_.GetScale();
        }
        if (effectPlacementFlags & 2) {
            effectPosition.z = 0;
            effectPosition.y = 0;
            effectPosition.x = 0;
        }
        params.unknown_2c_ = effectPosition;
        PlayEffect_02057fb4(effectManager, effectId, &params);
    }

    if (inline_ov000_02169850(combatantIndex)) {
        unsigned char* resultPanel = (unsigned char*)FindPartyMemberPanel_ov025_021dafd0((char*)(battleScene + Enum_ov025_021d8c30_14176), combatantIndex);
        if (resultPanel) {
            if (listOrder != 1 || entryKind == 0) {
                if (action->actionId_0_ != 0x3af && action->actionId_0_ != 0x39a && action->actionId_0_ != 0x3a0) {
                    short currHP = result->currHP_e_;
                    SetPartyMemberPanelHP_ov000_02176134((struct Struct_ov000_02176134*)resultPanel, currHP);
                    *(short*)(resultPanel + 0xc) = currHP;
                }
            }
            if (target && (target->redirectKinds_14_[1] == 8 || target->redirectKinds_14_[1] == 7 || target->redirectKinds_14_[1] == 6)) {
                if (result && (HasActionResultFlag_ov000_0215fd90(result, 0x22) || HasActionResultFlag_ov000_0215fd90(result, 0x2a))) {
                    short mp = result->currMP_10_;
                    SetPartyMemberPanelMP_ov000_02176150((struct Struct_ov000_021537b8_6*)resultPanel, mp);
                    *(short*)(resultPanel + 0xe) = mp;
                }
            } else {
                short mp = result->currMP_10_;
                SetPartyMemberPanelMP_ov000_02176150((struct Struct_ov000_021537b8_6*)resultPanel, mp);
                *(short*)(resultPanel + 0xe) = mp;
            }
            *(short*)(resultPanel + 8) = result->maxHP_12_;
            *(short*)(resultPanel + 0xa) = result->maxMP_14_;
            *(unsigned int*)(resultPanel + 0x28) = result->statusFlags_18_;
            SendPartyMemberPanelStats_ov000_0217616c(resultPanel);
            SetPartyMemberPanelInactiveCause_ov000_0216ff20((char*)resultPanel, result->inactiveCause_1d_);
            resultPanel[0x2f] = result->poisonType_1e_;
        }
    }

    if ((*(signed char**)(battleScene + Enum_ov025_021d8c30_672))[0x2a] == GetProtagonistObjectIndex_020100a8(gameState) && inline_ov000_02169850(combatantIndex) &&
        GetPartyMemberBaseByIndex_0200ff1c(gameState, combatantIndex)) {
        SendPartyMemberStatusValues_ov017_021c9d2c(combatantIndex, result->currHP_e_, result->maxHP_12_, result->currMP_10_, result->maxMP_14_, result->statusFlags_18_, 0, 0, 0);
    }

    *(unsigned int*)(battleScene + Enum_ov025_021d8c30_1132) |= 0x10;
    if (isDodging && !isOffBattlefield) {
        combatant->obj3D_.MaybeSetRegularAnimation(data_ov025_021ef3d0, 1);
        combatant->obj3D_.SetCurrentAnimationTime(dodgeAnimationTime);
    }
    if (isOffBattlefield) {
        ((struct Struct_ov025_021d8c30_7*)((unsigned char*)combatant + 0xc1))->idlePose_0_4_ = 0;
    }
end:
    return returnedResult;
}
