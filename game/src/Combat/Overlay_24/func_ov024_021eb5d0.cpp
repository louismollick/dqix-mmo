#include <globaldefs.h>
#include "Resource/ActionDataTables.h"

#if defined(jpn)
#define WORK_STRIDE_021eb5d0 0x488
#else
#define WORK_STRIDE_021eb5d0 0x448
#endif
#include "Combat/Overlay_0/GetCombatantByID.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif
struct Struct_0203d028_3 {
    unsigned short unknown_0_;
    char unknown_2_[0x132];
    struct BaseCombatStats* unknown_134_;
    struct ModifiableCombatStats* unknown_138_;
};
struct Struct_0203d028_2 {
    int unknown_0_;
    int unknown_4_;
    struct Struct_0203d028_3* unknown_8_[0xe9];
};

struct Struct_ov024_021eb5d0_15 {
    unsigned char unknown_0_0_ : 1;
    unsigned char unknown_0_1_ : 1;
    unsigned char unknown_0_2_ : 1;
    unsigned char unknown_0_3_ : 1;
    unsigned char unknown_0_4_ : 1;
    unsigned char unknown_0_5_ : 1;
    unsigned char isKnightWatchProtected_0_6_ : 1;
    unsigned char isCriticalHit_0_7_ : 1;
};

struct Struct_ov024_021eb5d0_17 {
    unsigned int id_0_0_ : 12;
    unsigned int unknown_1_4_ : 20;
};

struct Struct_ov024_021eb5d0_18 {
    unsigned int mpCost_0_0_ : 8;
    unsigned int targetSide_1_0_ : 2;
    unsigned int unknown_1_2_ : 4;
    unsigned int damageId_1_6_ : 8;
    unsigned int unknown_2_6_ : 6;
    unsigned int isMPFree_3_4_ : 1;
    unsigned int unknown_3_5_ : 3;
};

struct Struct_ov024_021eb5d0 {
    unsigned int unknown_0_0_ : 5;
    unsigned int effectType_0_5_ : 7;
    unsigned int actionType_1_4_ : 4;
    unsigned int unknown_2_0_ : 16;
};

struct Struct_ov024_021eb5d0_2 {
    unsigned int unknown_0_0_ : 19;
    unsigned int unknown_2_3_ : 5;
    unsigned int unknown_3_0_ : 8;
};

struct Struct_ov024_021eb5d0_3 {
    unsigned int unknown_0_0_ : 10;
    unsigned int unknown_1_2_ : 10;
    unsigned int partyCriticalMessageId_2_4_ : 10;
    unsigned int unknown_3_6_ : 2;
};

struct Struct_ov024_021eb5d0_4 {
    unsigned int enemyCriticalMessageId_0_0_ : 10;
    unsigned int unknown_1_2_ : 10;
    unsigned int coupDeGraceChanceBonus_2_4_ : 7;
    unsigned int unknown_3_3_ : 5;
};

struct Struct_ov024_021eaa50_2 {
    char unknown_0_[4];
    struct Struct_ov024_021eb5d0_17 idWord_4_;
    struct Struct_ov024_021eb5d0_18 unknown_8_;
    char unknown_c_[4];
    unsigned int flags_10_;
    char unknown_14_[4];
    struct Struct_ov024_021eb5d0 unknown_18_;
    struct Struct_ov024_021eb5d0_2 unknown_1c_;
    char unknown_20_[8];
    struct Struct_ov024_021eb5d0_3 unknown_28_;
    struct Struct_ov024_021eb5d0_4 unknown_2c_;
};

struct Struct_ov024_021eb5d0_5 {
    char unknown_0_[0xe];
    short combatantIndex_e_;
    unsigned short unknown_10_;
    char unknown_12_[5];
    unsigned char indexCount_17_;
    char unknown_18_[4];
    struct Struct_ov024_021eb5d0_15 flags_1c_;
    unsigned char unknown_1d_;
    char unknown_1e_[2];
    int pNext_20_;
};

struct Struct_ov024_021eb5d0_6 {
    unsigned long long resultFlags_0_;
    void* pMessages_8_;
    char unknown_c_[0x13];
    unsigned char messageCount_1f_;
};

struct Struct_ov024_021eb5d0_7 {
    char unknown_0_[0x18];
    float experienceMultiplier_18_;
    short drainedCombatantIndex_1c_;
    short unknown_1e_;
    short combatantIndex_20_;
    unsigned short currHP_22_;
    unsigned short currMP_24_;
};

struct Struct_ov024_021eb5d0_8 {
    char unknown_0_[0x10];
    unsigned short currMP_10_;
};

struct Struct_ov024_021eb5d0_9 {
    short actionId_0_;
    unsigned short originalActionId_2_;
    char unknown_4_[4];
    unsigned char actorCount_8_;
    char unknown_9_;
    unsigned char flags_a_;
    struct Struct_ov024_021eb5d0_15 flags_b_;
    struct Struct_ov024_021eb5d0_15 flags_c_;
    char unknown_d_[3];
    struct Struct_ov024_021eb5d0_7* pFirstActor_10_;
    char unknown_14_[4];
    unsigned short messageId_18_;
    char unknown_1a_[8];
    unsigned short criticalMessageId_22_;
    unsigned short redirectedCriticalMessageId_24_;
};

struct Struct_ov024_021eaa50 {
    short actionId_0_;
    unsigned short originalActionId_2_;
    char unknown_4_[5];
    unsigned char targetCount_9_;
};

struct Struct_ov024_021ea4d0 {
    int unknown_0_;
    struct Struct_ov024_021eb5d0_9* pCurrentAction_4_;
    struct Struct_ov024_021eb5d0_7* pActor_8_;
    struct Struct_ov024_021eb5d0_5* pTarget_c_;
    struct Struct_ov024_021eb5d0_10* pBattle_10_;
    int successCount_14_;
    int hitIndex_18_;
    float attackMultiplier_1c_;
    unsigned char partyRedirectTargets_20_[8];
    unsigned char enemyRedirectTargets_28_[0x10];
    unsigned char partyCounterStates_38_[4];
    unsigned char enemyCounterStates_3c_[8];
    short firstAffectedTargetIndex_44_;
    char unknown_46_;
    unsigned char spentTension_47_;
    char unknown_48_[0x20];
    struct Struct_ov024_021eb5d0_6* pDefeatResult_68_;
    unsigned char isSuperHighTensionRolled_6c_;
    unsigned char isMPCharged_6d_;
    unsigned char hasActionMessage_6e_;
    unsigned char unknown_6f_;
    unsigned char isRecoveryAllowed_70_;
    unsigned char isPartyTensionRaised_71_;
    unsigned char isPartyAttackRaised_72_;
    unsigned char isPartyDefenseRaised_73_;
    unsigned char hasTargetResult_74_;
    unsigned char isEffectApplied_75_;
    unsigned char isOriginalActor_76_;
    unsigned char isRedirected_77_;
    unsigned char hasExtraAttack_78_;
    unsigned char isTargetCovered_79_;
};

struct Struct_ov024_021eb5d0_6;
typedef struct Struct_ov024_021eb5d0_6* (Struct_ov024_021ea4d0::*Type_02000c9c_6)(short a, short b, struct Struct_ov024_021eaa50_2* rec, int dmg, int* flags, int cnt);

struct Struct_ov024_021eb5d0_11 {
    unsigned short currHP_0_;
    unsigned short currMP_2_;
    char unknown_4_[0x10];
    unsigned int statusFlags_14_;
    char unknown_18_[0xa];
    unsigned short unknown_22_;
    char unknown_24_[0x17];
    struct Struct_ov024_021eb5d0_15 unknown_3b_;
    struct Struct_ov024_021eb5d0_15 unknown_3c_;
};

struct Struct_ov024_021eb5d0_12 {
    char unknown_0_[0x138];
    struct Struct_ov024_021eb5d0_11* pCurrentStats_138_;

#if defined(jpn)
    char unknown_13c_[8];
#else
    char unknown1_13c_[0x14];
#endif
    unsigned char* pPartyMemberData_150_;
};

struct Struct_ov024_021eb5d0_10 {
    char unknown_0_[0x8e01];
    unsigned char targetCount_8e01_;
    unsigned char resultCount_8e02_;
    char unknown_8e03_;
    short lastDefeatedEnemyIndex_8e04_;
    signed char lastDefeatRecordIndex_8e06_;
    char unknown_8e07_[0x31];
    int recoilDamage_8e38_;
    float experienceMultiplier_8e3c_;
    float goldMultiplier_8e40_;
    char unknown_8e44_[0x10];
    short savedActorMP_8e54_;
    char unknown_8e56_[0x18];
    unsigned short sharedEvadeRoll_8e6e_;
    char unknown_8e70_[0x24];
    unsigned char isLethalHit_8e94_;
};

struct Struct_02000c9c_78 {
    unsigned char unknown_0_;
    char unknown_1_;
    short unknown_2_;
    short unknown_4_;
    short unknown_6_;
};

struct Struct_ov024_021eb5d0_13 {
    int pBattle_0_;
    int flags_4_;
};

struct Struct_ov024_021eb5d0_14 {
    unsigned int isGroupAttack_0_0_ : 1;
    unsigned int isAllEnemiesAttack_0_1_ : 1;
    unsigned int unknown_0_2_ : 30;
};

struct Struct_ov024_021eb5d0_16 {
    char unknown_0_[0x22];
    signed char selectedItemIndex_22_;
};

#define IN_RANGE_021eb5d0(x) (((x) >= 0 && (x) <= 3) ? 1 : 0)

extern "C" Type_02000c9c_6 data_ov024_021ff508[0x51];
extern "C" Type_02000c9c_6 gNullMemberFunctionPointer_020e6d5c;
extern "C" int data_ov024_02200144;
struct Struct_ov024_021fe718 {
    short combatantIndices_0_[8];
};
extern "C" struct Struct_ov024_021fe718 data_ov024_021fe718;
extern "C" float data_ov024_021fe738[4];
extern "C" struct Struct_ov024_021fe718 data_ov024_021fe788;
struct Struct_ov024_021fe8f0 {
    short combatantIndices_0_[32];
};
extern "C" struct Struct_ov024_021fe8f0 data_ov024_021fe8f0;

extern "C" struct Struct_ov024_021eaa50_2* FindActionData_02079e2c(char*, int);
extern "C" void* FindActionDamageData_02079ee0(void* actionTables, int damageId);
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" int CollectPartyActionTargets_ov000_021540c8(void*, void*, int);
extern "C" int func_ov000_0215440c(void* arg0, void* arg1, void* arg2);
extern "C" int func_ov024_021eaa50(struct Struct_ov024_021ea4d0* arg0, struct Struct_ov024_021eaa50* arg1, struct Struct_ov024_021eaa50_2* arg2, int arg3);
extern "C" short func_ov000_0215cda0(void* arg0);
extern "C" int func_ov024_021e8dc0(struct Struct_ov024_021ea4d0* arg0, int arg1, struct Struct_ov024_021eaa50_2* arg2, short* arg3, int arg4);
extern "C" int GetLevel_0202053c(void* gameObject);
struct Random;
float NextRandomFloatScaled(Random*, float, float, int);
int NextRandomMax(Random*, int);
struct GameObject;
extern "C" int HasZeroMPCost_ov024_021eadfc(GameObject*);
extern "C" int ReduceCombatantMP_ov000_0215a124(void* battle, int combatantIndex, int amount);
extern "C" int HasLearnedSkillEntry_02083b00(unsigned char* memberData, int skillEntryId);
extern "C" unsigned int GetSkillAdjustedMPCost_020dd290(void* member, unsigned int mpCost);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" int func_ov024_021eb47c(Struct_ov024_021ea4d0*, int);
extern "C" void GetBattleRecords_020ac4c0(void* records);
struct Struct_020a0530;
extern "C" void func_020a0530(Struct_020a0530*, unsigned int);
struct Struct_020a01b8;
extern "C" void func_020a01b8(Struct_020a01b8*, unsigned int);
extern "C" void SetBattleRecords_020ac494(void* records);
extern "C" int func_ov000_02159c58(void* arg0, int arg1);
struct Struct_020a0674;
extern "C" void func_020a0674(Struct_020a0674*, unsigned int);
struct Struct_020a017c;
extern "C" void func_020a017c(Struct_020a017c*, unsigned int);
struct BattleAction_ov000_0215440c;
extern "C" struct Struct_ov024_021eb5d0_5* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c*, int);
struct Struct_ov024_021ea4d0_2;
extern "C" int func_ov024_021ea4d0(Struct_ov024_021ea4d0*, Struct_ov024_021ea4d0_2*);
extern "C" int func_ov024_021ea500(struct Struct_ov024_021ea4d0* arg0, struct Struct_ov024_021eaa50_2* arg1, int arg2);
extern "C" int RollCriticalHit_ov000_02156cc4(void* battle, int attackerIndex, struct Struct_ov024_021eaa50_2* actionData, int hitCount);
struct Struct_02010088;
extern "C" int IsDead_02010088(Struct_02010088*);
extern "C" int HasLeftBattle_ov024_021e6798(GameObject*);
extern "C" struct Struct_ov024_021eb5d0_5* GetNextActionTarget_ov000_0215e938(void* battle);
struct Struct_ov000_0215fef0;
extern "C" void InitActionTarget_ov000_0215fef0(Struct_ov000_0215fef0*);
extern "C" short func_ov000_02154c68(void* arg0, int arg1, struct Struct_ov024_021eaa50_2* arg2);
extern "C" int RedirectToCoveringAlly_ov024_021e9b74(struct Struct_ov024_021ea4d0* actionRunner, int actorIndex, short* targetIndex, struct Struct_ov024_021eaa50_2* action);
extern "C" int RedirectOrCounterAction_ov024_021e9f68(struct Struct_ov024_021ea4d0* actionRunner, short* actorIndex, short* targetIndex, struct Struct_ov024_021eaa50_2* action, unsigned char* isReflected);
extern "C" int func_ov024_021ea584(struct Struct_ov024_021ea4d0* arg0, int arg1, int arg2, struct Struct_ov024_021eaa50_2* arg3);
extern "C" void func_ov000_0215cd80(void* arg0);
extern "C" int func_ov000_02156f98(void* arg0, int arg1, struct Struct_ov024_021eaa50_2* arg2);
extern "C" int func_ov000_02156e30(void* arg0, int arg1, int arg2, struct Struct_ov024_021eaa50_2* arg3);
extern "C" int RollActionHit_ov000_02156648(void* battle, int attackerIndex, int targetIndex, struct Struct_ov024_021eb5d0_5* target, struct Struct_ov024_021eaa50_2* actionData, struct Struct_ov024_021eb5d0_9* action, int isHitGuaranteed);
int GetAttackBaseDamage(int*, int, int, int*, int*);
extern "C" void func_ov024_021da550(int* arg0);
extern "C" int func_ov024_021da55c(int* arg0, void* arg1, unsigned short arg2, unsigned short arg3, int arg4, struct Struct_ov024_021eaa50_2* arg5, int arg6);
extern "C" unsigned char* func_02053c6c(unsigned char*);
extern "C" float func_02074948(int arg0);
extern "C" int CalculateFollowUpHitDamage_ov024_021e67c8(struct Struct_ov024_021ea4d0* actionRunner, int actorIndex, int targetIndex);
extern "C" int CalculateFinalHitDamage_ov024_021e6948(struct Struct_ov024_021ea4d0* actionRunner, int targetIndex, int firstHitDamage, int earlierHitCount);
extern "C" int CalculateFinalDamage_ov024_021e6a90(struct Struct_ov024_021ea4d0* actionRunner, int actorIndex, int targetIndex, struct Struct_ov024_021eaa50_2* action, unsigned short baseDamage);
struct Party_02048150;
extern "C" int IsInParty_02086ef0(Party_02048150*, int);
extern "C" void IncrementQuestBattleCounter_ov000_0215a8d4(unsigned char*, int);
struct Struct_ov024_021da670_6;
extern "C" int HasTension_ov024_021da998(Struct_ov024_021da670_6*);
struct Struct_ov024_021dd028_5;
extern "C" int HasSuperHighTension_ov024_021dd260(Struct_ov024_021dd028_5*);
extern "C" void SetActionResultFlag_ov000_02159eac(void* battle, void* flags, unsigned char flagIndex);
extern "C" void AddActionResultMessage_ov000_0215a88c(void*, void*, int);
extern "C" void AppendTargetResult_ov000_0215ffc4(void* target, void* result, int listIndex);
extern "C" int RollMPAbsorption_ov000_021573a8(void* random, int actorIndex, int targetIndex, int damage);
extern "C" struct Struct_ov024_021eb5d0_6* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void SetActionResult_ov000_0215ccbc(void* battle, struct Struct_ov024_021eb5d0_6* result, void* combatant, short amount, short currHP, int currMP, unsigned long long flags, unsigned char isCriticalHit);
extern "C" struct Struct_ov024_021eb5d0_8* GetTargetResult_ov000_0215fff4(void* target, int index, int listIndex);
extern "C" int func_ov000_02157288(void* arg0, int arg1, struct Struct_ov024_021eaa50_2* arg2);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, unsigned long long flags, int isCriticalHit);
struct Struct_ov024_021da9e0_4;
extern "C" void func_ov024_021eb4e4(Struct_ov024_021da9e0_4*, int);
extern "C" short RestoreCombatantMP_ov000_0215a1d4(void* battle, int combatantIndex, int amount, short* restoredAmount);
extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int combatantIndex, int partyMessageId, int enemyMessageId);
extern "C" void AppendActorResult_ov000_0215fe84(void* actor, void* result, int listIndex);
extern "C" void ApplyWeaponAddedEffects_ov024_021e4c04(struct Struct_ov024_021ea4d0* actionRunner, int attackerIndex, int targetIndex, struct Struct_ov024_021eaa50_2* action, int amount);
extern "C" void func_ov024_021e556c(struct Struct_ov024_021ea4d0* arg0, int arg1, int arg2, struct Struct_ov024_021eaa50_2* arg3, int arg4);
struct ActionTarget_ov000_0215767c_4;
struct BattleAction_ov000_0215767c_5;
extern "C" void AppendActionTarget_ov000_021600cc(BattleAction_ov000_0215767c_5*, ActionTarget_ov000_0215767c_4*);
extern "C" int func_ov024_021eb1ec(void*, int);
extern "C" int func_ov024_021eb2b4(struct Struct_ov024_021ea4d0* arg0);
extern "C" int func_ov024_021eb344(struct Struct_ov024_021ea4d0* arg0, int arg1, int arg2);
extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char*);
extern "C" void func_ov024_021eb3e0(struct Struct_ov024_021ea4d0* arg0, int arg1);
extern "C" void QueueSuperHighTensionOrCoupDeGraceAction_ov000_0215af54(void* battle, int combatantIndex, int isCoupDeGrace);
struct Struct_0208978c;
extern "C" void func_0208978c(Struct_0208978c*, short);
extern "C" int CollectEnemyCombatantIndices_ov000_0215eb1c(void* battle, short* indices, int maxCount, int filterFlags);
extern "C" int TryEnrageEnemy_ov024_021eb08c(struct Struct_ov024_021ea4d0* actionRunner, int actorIndex, int enemyIndex, int rageTrigger);
extern "C" void QueueRageAction_ov000_0215a908(void* battle, int enemyIndex);
extern "C" int IsCombatantIncapacitated_ov000_02155f9c(void* battle, int combatantIndex, int isConfusionCounted);
extern "C" void func_ov024_021e6060(struct Struct_ov024_021ea4d0* arg0, int arg1, struct Struct_ov024_021eaa50_2* arg2, int arg3);
extern "C" void func_ov024_021e6104(struct Struct_ov024_021ea4d0* arg0, int arg1, struct Struct_ov024_021eaa50_2* arg2);
extern "C" void ReturnDamageToActor_ov024_021e62cc(struct Struct_ov024_021ea4d0* actionRunner, int actorIndex, struct Struct_ov024_021eaa50_2* action);
extern "C" int func_02085038(char*);
extern "C" int func_ov000_02159d24(void* arg0, int arg1);
struct BattleAction_ov000_0215440c_2;
extern "C" struct Struct_ov024_021eb5d0_7* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2*, int);
extern "C" void ClearSuperHighTension_020881ac(void* stats);
extern "C" void ClearTension_02088234(void* stats);
extern "C" void func_ov024_021e80e4(struct Struct_ov024_021ea4d0* arg0, struct Struct_ov024_021eb5d0_9* arg1, struct Struct_ov024_021eaa50_2* arg2, int arg3, int arg4, struct Struct_ov024_021eaa50_2* arg5);
extern "C" unsigned short func_ov024_021e99d8(struct Struct_ov024_021ea4d0* arg0, struct Struct_ov024_021eb5d0_9* arg1, struct Struct_ov024_021eaa50_2* arg2);
extern "C" void* GetBattleScene_ov000_02160130();
extern "C" char* GetBattleUI_ov000_02160f08(void* battleScene);
extern "C" int ConsumeBattleItem_020ddb38(int memberIndex, int itemIndex, void* panel, void* random);
extern "C" int IsProtagonistOrProtagonistCompanion_ov000_0215fd24(int, int);
extern "C" void SendPartyMemberEquippedItems_ov017_021c3fb4(unsigned short memberIndex, int requestModelLoad);
extern "C" void AddCombatantMessageResult_ov000_021584e8(void* battle, void* result, void* combatant, void* actor, int messageId, int flagIndex);
extern "C" void CalculatePartyMemberStats_02083e28(unsigned char* memberData, int outStats);
void ApplyCombatantBuffs(int, int);
struct GameState;
extern "C" void* GetParty_02010828(GameState*);

// USA: RunBattleAction_ov024_021eb5d0
extern "C" ARM void RunBattleAction_ov024_021eb5d0(struct Struct_ov024_021ea4d0* actionRunner, struct Struct_ov024_021eb5d0_10* battle, struct Struct_ov024_021eb5d0_9* action, struct Struct_ov024_021eaa50* plannedAction, unsigned char isRepeatedAction) {
    struct Struct_ov024_021eb5d0_13 damageState;
    unsigned long long mpRestoreFlags;
    unsigned long long tensionLossFlags;
    short currentActorIndex;
    short currentTargetIndex;
    short restoredMP;
    unsigned char isReflected;
    struct Struct_ov024_021fe8f0 targetIndices;
    struct Struct_ov024_021fe718 enemyIndices;
    struct Struct_ov024_021fe718 remainingEnemyIndices;
    unsigned char coupDeGraceRecords[0xb0];
    unsigned char groupCoupDeGraceRecords[0xb0];
    int initFlags = data_ov024_02200144;
    if ((initFlags & 1) == 0) {
        data_ov024_021ff508[0x1e] = gNullMemberFunctionPointer_020e6d5c;
        data_ov024_021ff508[0x22] = gNullMemberFunctionPointer_020e6d5c;
        data_ov024_021ff508[0x3b] = gNullMemberFunctionPointer_020e6d5c;
        data_ov024_021ff508[0x3c] = gNullMemberFunctionPointer_020e6d5c;
        data_ov024_02200144 = initFlags | 1;
    }
    actionRunner->pBattle_10_ = battle;
    actionRunner->pCurrentAction_4_ = action;
    actionRunner->pActor_8_ = action->pFirstActor_10_;
    struct Struct_0203d028_2* gameState = (Struct_0203d028_2*)GameState::GetInstance();
    ActionTables_02108e10* actionTables = GetActionTables_020797dc();
    struct Struct_ov024_021eaa50_2* actionData = FindActionData_02079e2c((char*)actionTables, actionRunner->pCurrentAction_4_->actionId_0_);
    if (actionData == 0) return;
    actionRunner->isMPCharged_6d_ = 1;
    actionRunner->hasActionMessage_6e_ = 0;
    actionRunner->attackMultiplier_1c_ = 1.0f;
    actionRunner->spentTension_47_ = 0;
    memset(actionRunner->partyRedirectTargets_20_, -1, 8);
    memset(actionRunner->enemyRedirectTargets_28_, -1, 0x10);
    memset(actionRunner->partyCounterStates_38_, 0, 4);
    memset(actionRunner->enemyCounterStates_3c_, 0, 8);
    actionRunner->pCurrentAction_4_->flags_b_.unknown_0_3_ = 1;
    battle->lastDefeatedEnemyIndex_8e04_ = -1;
    battle->lastDefeatRecordIndex_8e06_ = -1;
    int effectType = actionData->unknown_18_.effectType_0_5_;
    if (effectType >= 0x51) effectType = 0;
    if (data_ov024_021ff508[effectType] == 0) effectType = 0;
    void* random = actionRunner->pBattle_10_;
    const short actorIndex = actionRunner->pCurrentAction_4_->pFirstActor_10_->combatantIndex_20_;
    struct Struct_ov024_021eb5d0_12* actor = (struct Struct_ov024_021eb5d0_12*)GetCombatantByID((int)random, actorIndex);
    short redirectedCriticalActorIndex = -1;
    if (data_ov024_021ff508[effectType] == 0) return;
    actionRunner->pCurrentAction_4_->actionId_0_ = func_ov024_021eaa50(actionRunner, plannedAction, actionData, isRepeatedAction);
    actionRunner->pCurrentAction_4_->originalActionId_2_ = plannedAction->originalActionId_2_;
    actionData = FindActionData_02079e2c((char*)actionTables, actionRunner->pCurrentAction_4_->actionId_0_);
    if (actionData == 0) return;
    effectType = actionData->unknown_18_.effectType_0_5_;
    if (effectType >= 0x51) effectType = 0;
    if (data_ov024_021ff508[effectType] == 0) effectType = 0;
    void* actionDamageData = FindActionDamageData_02079ee0(actionTables, actionData->unknown_8_.damageId_1_6_);
    targetIndices = data_ov024_021fe8f0;
    unsigned char targetCount;
    if (IN_RANGE_021eb5d0(actorIndex)) targetCount = CollectPartyActionTargets_ov000_021540c8(actionRunner->pBattle_10_, plannedAction, (int)targetIndices.combatantIndices_0_);
    else targetCount = func_ov000_0215440c(actionRunner->pBattle_10_, plannedAction, targetIndices.combatantIndices_0_);
    if (actionData->idWord_4_.id_0_0_ == 0xa8 || actionData->idWord_4_.id_0_0_ == 0x14a) {
        if (actorIndex == targetIndices.combatantIndices_0_[0]) {
            plannedAction->actionId_0_ = 0x3ac;
            plannedAction->targetCount_9_ = 1;
            actionRunner->pCurrentAction_4_->originalActionId_2_ = actionData->idWord_4_.id_0_0_;
            actionRunner->pCurrentAction_4_->actionId_0_ = 0x3ac;
            actionData = FindActionData_02079e2c((char*)actionTables, actionRunner->pCurrentAction_4_->actionId_0_);
            if (actionData == 0) return;
            effectType = actionData->unknown_18_.effectType_0_5_;
            if (effectType >= 0x51) effectType = 0;
            if (data_ov024_021ff508[effectType] == 0) effectType = 0;
        }
    }
    if (actionData->idWord_4_.id_0_0_ == 0xb7 || actionData->idWord_4_.id_0_0_ == 0xb8) {
        if (actorIndex == targetIndices.combatantIndices_0_[0]) {
            plannedAction->actionId_0_ = 0x3ad;
            plannedAction->targetCount_9_ = 1;
            actionRunner->pCurrentAction_4_->originalActionId_2_ = actionData->idWord_4_.id_0_0_;
            actionRunner->pCurrentAction_4_->actionId_0_ = 0x3ad;
            actionData = FindActionData_02079e2c((char*)actionTables, actionRunner->pCurrentAction_4_->actionId_0_);
            if (actionData == 0) return;
            effectType = actionData->unknown_18_.effectType_0_5_;
            if (effectType >= 0x51) effectType = 0;
            if (data_ov024_021ff508[effectType] == 0) effectType = 0;
        }
    }
    if (actionData->idWord_4_.id_0_0_ == 0x61) {
        targetCount = 2;
        targetIndices.combatantIndices_0_[1] = targetIndices.combatantIndices_0_[0];
    }
    if (actionData->idWord_4_.id_0_0_ == 0x79) {
        targetIndices.combatantIndices_0_[targetCount] = func_ov000_0215cda0(actionRunner->pBattle_10_);
        targetCount = targetCount + 1;
    }
    actionRunner->hasExtraAttack_78_ = 0;
    targetCount = func_ov024_021e8dc0(actionRunner, actorIndex, actionData, targetIndices.combatantIndices_0_, targetCount);
    damageState.flags_4_ = 0;
    actionRunner->successCount_14_ = 0;
    actionRunner->firstAffectedTargetIndex_44_ = -1;
    actionRunner->pBattle_10_->recoilDamage_8e38_ = 0;
    if (actionData->idWord_4_.id_0_0_ == 0x200 || actionData->idWord_4_.id_0_0_ == 0x20c) {
        struct Struct_ov024_021eb5d0_12* actorPartyMember = (struct Struct_ov024_021eb5d0_12*)(void*)GetPartyMemberBaseByIndex_0200ff1c((GameState*)gameState, actorIndex);
        switch (actionData->idWord_4_.id_0_0_) {
        case 0x200:
            if (actorPartyMember != 0) {
                int level = GetLevel_0202053c(actorPartyMember);
                float highestMultiplier = 1.0f + 0.01f * (11.0f + (float)(unsigned int)level);
                if (highestMultiplier > 2.0f) highestMultiplier = 2.0f;
                actionRunner->pBattle_10_->experienceMultiplier_8e3c_ = NextRandomFloatScaled((Random*)random, 1.1f, highestMultiplier, 1);
                actionRunner->pCurrentAction_4_->pFirstActor_10_->experienceMultiplier_18_ = actionRunner->pBattle_10_->experienceMultiplier_8e3c_;
            }
            break;
        case 0x20c:
            actionRunner->pBattle_10_->experienceMultiplier_8e3c_ = NextRandomFloatScaled((Random*)random, 1.5f, 3.0f, 1);
            actionRunner->pBattle_10_->goldMultiplier_8e40_ = actionRunner->pBattle_10_->experienceMultiplier_8e3c_;
            break;
        }
    }
    actionRunner->isSuperHighTensionRolled_6c_ = 0;
    if (actionData->idWord_4_.id_0_0_ == 0x1ff || actionData->idWord_4_.id_0_0_ == 0x20b) {
        int superHighTensionRoll = NextRandomMax((Random*)actionRunner->pBattle_10_, 0x64);
        int superHighTensionChance = 0;
        switch (actionData->idWord_4_.id_0_0_) {
        case 0x1ff:
            superHighTensionChance = 0x32;
            break;
        case 0x20b:
            superHighTensionChance = 0x46;
            break;
        }
        if (superHighTensionRoll < superHighTensionChance) actionRunner->isSuperHighTensionRolled_6c_ = 1;
    }
    unsigned char isMPSpent = 0;
    actionRunner->isPartyTensionRaised_71_ = isMPSpent;
    actionRunner->isPartyAttackRaised_72_ = isMPSpent;
    actionRunner->isPartyDefenseRaised_73_ = isMPSpent;
    actionRunner->pBattle_10_->savedActorMP_8e54_ = isMPSpent;
    if (actor != 0) {
        actionRunner->pBattle_10_->savedActorMP_8e54_ = actor->pCurrentStats_138_->currMP_2_;
        if (!IN_RANGE_021eb5d0(actorIndex)) {
            if (actor->pCurrentStats_138_->currMP_2_ >= 0xff) actionRunner->isMPCharged_6d_ = 0;
        }
        if (HasZeroMPCost_ov024_021eadfc((GameObject*)actor) != 0) actionRunner->isMPCharged_6d_ = 0;
        if (isRepeatedAction != 0) actionRunner->isMPCharged_6d_ = 0;
        if (actionData->unknown_8_.isMPFree_3_4_ != 0) actionRunner->isMPCharged_6d_ = 0;
        if (actionRunner->isMPCharged_6d_ != 0) {
            isMPSpent = 1;
            unsigned int mpCost = actionData->unknown_8_.mpCost_0_0_;
            if (mpCost >= 0xff) {
                mpCost = actor->pCurrentStats_138_->currMP_2_;
                ReduceCombatantMP_ov000_0215a124(actionRunner->pBattle_10_, actorIndex, mpCost);
            } else {
                if (IN_RANGE_021eb5d0(actorIndex)) {
                    struct Struct_ov024_021eb5d0_12* mpPayer = (struct Struct_ov024_021eb5d0_12*)(void*)GetPartyMemberBaseByIndex_0200ff1c((GameState*)gameState, actorIndex);
                    if (mpPayer != 0 && HasLearnedSkillEntry_02083b00(mpPayer->pPartyMemberData_150_, 0x106) != 0) mpCost = GetSkillAdjustedMPCost_020dd290(mpPayer, mpCost);
                }
                ReduceCombatantMP_ov000_0215a124(actionRunner->pBattle_10_, actorIndex, mpCost);
            }
        }
    }
    if (actorIndex == GetProtagonistObjectIndex_020100a8((GameState*)gameState)) {
        if (func_ov024_021eb47c(actionRunner, actionData->idWord_4_.id_0_0_) != 0) {
            GetBattleRecords_020ac4c0(coupDeGraceRecords);
            func_020a0530((Struct_020a0530*)coupDeGraceRecords, 1);
            func_020a01b8((Struct_020a01b8*)(coupDeGraceRecords + 0x68), 1);
            SetBattleRecords_020ac494(coupDeGraceRecords);
        }
        if (func_ov000_02159c58(actionRunner->pBattle_10_, (unsigned short)actionData->idWord_4_.id_0_0_) != 0) {
            GetBattleRecords_020ac4c0(groupCoupDeGraceRecords);
            func_020a0674((Struct_020a0674*)groupCoupDeGraceRecords, 1);
            func_020a017c((Struct_020a017c*)(groupCoupDeGraceRecords + 0x68), 1);
            SetBattleRecords_020ac494(groupCoupDeGraceRecords);
        }
    }
    if (isRepeatedAction != 0) {
        targetCount = plannedAction->targetCount_9_;
        for (int i = 0; i < plannedAction->targetCount_9_; i++) {
            targetIndices.combatantIndices_0_[i] = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)plannedAction, i)->combatantIndex_e_;
        }
    }
    int totalDamage = 0;
    actionRunner->hitIndex_18_ = 0;
    int firstHitDamage = 0;
    unsigned char isCriticalRolledPerTarget = 1;
    unsigned char isSharedCriticalHit = totalDamage;
    int isCriticalRolledOnce = totalDamage;
    struct Struct_ov024_021eaa50_2* messageActionData = actionData;
    if (func_ov024_021ea4d0(actionRunner, (Struct_ov024_021ea4d0_2*)actionData) != 0) isCriticalRolledOnce = 1;
    if (func_ov024_021ea500(actionRunner, actionData, actorIndex) != 0) isCriticalRolledOnce = 1;
    if (isCriticalRolledOnce != 0) {
        isCriticalRolledPerTarget = 0;
        if (RollCriticalHit_ov000_02156cc4(actionRunner->pBattle_10_, actorIndex, actionData, targetCount) != 0) {
            isSharedCriticalHit = 1;
            actionRunner->pCurrentAction_4_->flags_a_ |= 1;
        }
    }
    int hitIndex;
    short previousTargetIndex;
    unsigned char hasCounterattack = 0;
    actionRunner->isTargetCovered_79_ = 0;
    previousTargetIndex = hasCounterattack - 1;
    for (hitIndex = hasCounterattack; hitIndex < targetCount; hitIndex++, actionRunner->hitIndex_18_ = actionRunner->hitIndex_18_ + 1) {
        if (IsDead_02010088((Struct_02010088*)actor) != 0) break;
        if (HasLeftBattle_ov024_021e6798((GameObject*)actor) != 0) break;
        if (effectType == 0x21 && actorIndex == targetIndices.combatantIndices_0_[hitIndex]) continue;
        actionRunner->pTarget_c_ = GetNextActionTarget_ov000_0215e938(actionRunner->pBattle_10_);
        struct Struct_ov024_021eb5d0_5* target = actionRunner->pTarget_c_;
        if (target == 0) return;
        InitActionTarget_ov000_0215fef0((Struct_ov000_0215fef0*)target);
        target->pNext_20_ = 0;
        actionRunner->pTarget_c_->combatantIndex_e_ = targetIndices.combatantIndices_0_[hitIndex];
        int targetDamage = 0;
        actionRunner->pTarget_c_->indexCount_17_ = actionRunner->pTarget_c_->indexCount_17_ + 1;
        actionRunner->isRecoveryAllowed_70_ = 1;
        actionRunner->unknown_6f_ = 1;
        actionRunner->hasTargetResult_74_ = 0;
        actionRunner->pBattle_10_->sharedEvadeRoll_8e6e_ = NextRandomMax((Random*)actionRunner->pBattle_10_, 0x64);
        targetIndices.combatantIndices_0_[hitIndex] = func_ov000_02154c68(actionRunner->pBattle_10_, targetIndices.combatantIndices_0_[hitIndex], actionData);
        actionRunner->pTarget_c_->combatantIndex_e_ = targetIndices.combatantIndices_0_[hitIndex];
        if (actionData->idWord_4_.id_0_0_ == 0x79 && actionRunner->hitIndex_18_ == (targetCount - 1)) {
            struct Struct_ov024_021eb5d0_12* lastHitTarget = (struct Struct_ov024_021eb5d0_12*)GetCombatantByID((int)actionRunner->pBattle_10_, targetIndices.combatantIndices_0_[hitIndex]);
            if (lastHitTarget == 0 || IsDead_02010088((Struct_02010088*)lastHitTarget) != 0 ||
                HasLeftBattle_ov024_021e6798((GameObject*)lastHitTarget) != 0) {
                targetIndices.combatantIndices_0_[hitIndex] = func_ov000_0215cda0(actionRunner->pBattle_10_);
                if (targetIndices.combatantIndices_0_[hitIndex] < 0) continue;
                actionRunner->pTarget_c_->combatantIndex_e_ = targetIndices.combatantIndices_0_[hitIndex];
            }
        }
        if (effectType != 0x12 && effectType != 0x21) {
            struct Struct_ov024_021eb5d0_12* targetCombatant = (struct Struct_ov024_021eb5d0_12*)GetCombatantByID((int)actionRunner->pBattle_10_, targetIndices.combatantIndices_0_[hitIndex]);
            if (targetCombatant == 0) continue;
            if (IsDead_02010088((Struct_02010088*)targetCombatant) != 0) continue;
        }
        int damage = 0;
        currentActorIndex = actorIndex;
        currentTargetIndex = targetIndices.combatantIndices_0_[hitIndex];
        if (previousTargetIndex != targetIndices.combatantIndices_0_[hitIndex]) {
            actionRunner->isTargetCovered_79_ = 0;
            previousTargetIndex = currentTargetIndex;
        }
        struct Struct_ov024_021eaa50_2* appliedActionData = actionData;
        int isCovered = RedirectToCoveringAlly_ov024_021e9b74(actionRunner, currentActorIndex, &currentTargetIndex, actionData);
        if (isCovered != 0) {
            if (IN_RANGE_021eb5d0(currentTargetIndex)) actionRunner->pCurrentAction_4_->flags_c_.unknown_0_2_ = 1;
            else actionRunner->pCurrentAction_4_->flags_c_.unknown_0_5_ = 1;
        }
        if (actionRunner->isTargetCovered_79_ != 0 && isCovered == 0) continue;
        actionRunner->isOriginalActor_76_ = 1;
        actionRunner->isRedirected_77_ = 0;
        isReflected = 0;
        int targetIndexBeforeRedirect = currentTargetIndex;
        int isCounterattack = RedirectOrCounterAction_ov024_021e9f68(actionRunner, &currentActorIndex, &currentTargetIndex, actionData, &isReflected);
        if (isCounterattack != 0) hasCounterattack = 1;
        if (currentActorIndex != actorIndex) {
            messageActionData = actionData;
            if (IN_RANGE_021eb5d0(targetIndexBeforeRedirect)) actionRunner->pCurrentAction_4_->flags_c_.unknown_0_2_ = 1;
            else actionRunner->pCurrentAction_4_->flags_c_.unknown_0_5_ = 1;
        }
        if (isCounterattack == 0 && actionRunner->isRedirected_77_ == 0) func_ov024_021ea584(actionRunner, currentActorIndex, currentTargetIndex, actionData);
        else func_ov000_0215cd80(actionRunner->pBattle_10_);
        if (effectType != 0x12 && effectType != 0x21) {
            struct Struct_ov024_021eb5d0_12* currentTarget = (struct Struct_ov024_021eb5d0_12*)GetCombatantByID((int)actionRunner->pBattle_10_, currentTargetIndex);
            if (currentTarget == 0) continue;
            if (IsDead_02010088((Struct_02010088*)currentTarget) != 0) continue;
        }
        if (isCounterattack != 0) {
            appliedActionData = FindActionData_02079e2c((char*)actionTables, 1);
            messageActionData = appliedActionData;
            actionRunner->pTarget_c_->unknown_1d_ = (actionRunner->pTarget_c_->unknown_1d_ & ~1u) | 1;
            if (appliedActionData != 0) actionDamageData = FindActionDamageData_02079ee0(actionTables, appliedActionData->unknown_8_.damageId_1_6_);
        }
        if (appliedActionData == 0) appliedActionData = actionData;
        if (isCounterattack != 0 || actionRunner->isRedirected_77_ != 0 || isReflected != 0) {
            if (isCriticalRolledPerTarget != 0) {
                if (actionData->idWord_4_.id_0_0_ == 0x70 || actionData->idWord_4_.id_0_0_ == 0x48) {
                    if (NextRandomMax((Random*)actionRunner->pBattle_10_, 2) == 0) actionRunner->pCurrentAction_4_->flags_a_ |= 1;
                } else {
                    if (RollCriticalHit_ov000_02156cc4(actionRunner->pBattle_10_, actorIndex, actionData, targetCount) != 0) actionRunner->pCurrentAction_4_->flags_a_ |= 1;
                }
            } else {
                if (isSharedCriticalHit != 0) actionRunner->pCurrentAction_4_->flags_a_ |= 1;
            }
            if (RollCriticalHit_ov000_02156cc4(actionRunner->pBattle_10_, currentActorIndex, appliedActionData, targetCount) != 0) {
                actionRunner->pTarget_c_->flags_1c_.isCriticalHit_0_7_ = 1;
                if (isReflected != 0) actionRunner->pCurrentAction_4_->flags_a_ |= 0x40;
                else actionRunner->pCurrentAction_4_->flags_a_ |= 0x20;
                if (redirectedCriticalActorIndex < 0) redirectedCriticalActorIndex = currentActorIndex;
            }
        } else {
            if (isCriticalRolledPerTarget != 0) {
                if (RollCriticalHit_ov000_02156cc4(actionRunner->pBattle_10_, currentActorIndex, appliedActionData, targetCount) != 0) {
                    actionRunner->pTarget_c_->flags_1c_.isCriticalHit_0_7_ = 1;
                    actionRunner->pCurrentAction_4_->flags_a_ |= 1;
                }
            } else {
                actionRunner->pTarget_c_->flags_1c_.isCriticalHit_0_7_ = isSharedCriticalHit;
            }
        }
        unsigned char isHit = 0;
        if (func_ov000_02156f98(actionRunner->pBattle_10_, currentTargetIndex, appliedActionData) != 0) {
            actionRunner->pCurrentAction_4_->flags_a_ |= 4;
            actionRunner->pTarget_c_->flags_1c_.unknown_0_1_ = 1;
        } else if (func_ov000_02156e30(actionRunner->pBattle_10_, currentActorIndex, currentTargetIndex, appliedActionData) != 0) {
            actionRunner->pCurrentAction_4_->flags_a_ |= 2;
            actionRunner->pTarget_c_->flags_1c_.unknown_0_2_ = 1;
        }
        actionRunner->pBattle_10_->isLethalHit_8e94_ = 0;
        unsigned char isFollowUpHit = 0;
        if (appliedActionData->idWord_4_.id_0_0_ == 0x61 && actionRunner->hitIndex_18_ > 0) {
            isFollowUpHit = 1;
            actionRunner->pTarget_c_->flags_1c_.unknown_0_1_ = 0;
            actionRunner->pTarget_c_->flags_1c_.unknown_0_2_ = 0;
            actionRunner->pTarget_c_->flags_1c_.isCriticalHit_0_7_ = 0;
        }
        unsigned char isFinalHit = 0;
        if (appliedActionData->idWord_4_.id_0_0_ == 0x79 && actionRunner->hitIndex_18_ == (targetCount - 1)) isFinalHit = 1;
        if (RollActionHit_ov000_02156648(actionRunner->pBattle_10_, currentActorIndex, currentTargetIndex, actionRunner->pTarget_c_, appliedActionData, actionRunner->pCurrentAction_4_, isFollowUpHit) != 0) {
            int baseDamage = GetAttackBaseDamage((int*)actionRunner, currentActorIndex, currentTargetIndex, (int*)appliedActionData, (int*)actionDamageData);
            func_ov024_021da550(&damageState.pBattle_0_);
            damage = func_ov024_021da55c(&damageState.pBattle_0_, battle, currentActorIndex, currentTargetIndex, targetCount, appliedActionData, baseDamage);
            if (appliedActionData->idWord_4_.id_0_0_ == 0x70 || appliedActionData->idWord_4_.id_0_0_ == 0x48) {
                if (damage > 0) {
                    if (isCounterattack != 0 || actionRunner->isRedirected_77_ != 0) actionRunner->pCurrentAction_4_->flags_a_ |= 0x20;
                    else actionRunner->pCurrentAction_4_->flags_a_ |= 1;
                    if (redirectedCriticalActorIndex < 0) redirectedCriticalActorIndex = currentActorIndex;
                    actionRunner->pTarget_c_->flags_1c_.isCriticalHit_0_7_ = 1;
                    if (IN_RANGE_021eb5d0(currentTargetIndex)) {
                        struct Struct_ov024_021eb5d0_12* criticalTarget = (struct Struct_ov024_021eb5d0_12*)(void*)GetPartyMemberBaseByIndex_0200ff1c((GameState*)gameState, currentTargetIndex);
                        unsigned char* criticalTargetData = func_02053c6c((unsigned char*)criticalTarget);
                        if (criticalTarget != 0 && criticalTargetData != 0) {
                            if (*(short*)(criticalTargetData + 0x2cc) > 0) {
                                if (HasLearnedSkillEntry_02083b00(criticalTarget->pPartyMemberData_150_, 0x28) != 0) {
                                    actionRunner->pCurrentAction_4_->flags_a_ |= 2;
                                    actionRunner->pTarget_c_->flags_1c_.unknown_0_2_ = 1;
                                }
                            }
                        }
                    }
                } else {
                    damage = 0;
                }
            }
            if ((appliedActionData->flags_10_ & 0x20000) != 0) {
                unsigned char isHitFalloffApplied = 1;
                if (appliedActionData->idWord_4_.id_0_0_ == 1 || appliedActionData->idWord_4_.id_0_0_ == 2) {
                    if (IN_RANGE_021eb5d0(currentActorIndex)) {
                        struct Struct_ov024_021eb5d0_12* attackingMember = (struct Struct_ov024_021eb5d0_12*)(void*)GetPartyMemberBaseByIndex_0200ff1c((GameState*)gameState, currentActorIndex);
                        if (attackingMember != 0) {
                            struct Struct_ov024_021eb5d0_14* attackScopeFlags = (struct Struct_ov024_021eb5d0_14*)(attackingMember->pPartyMemberData_150_ + 0x2f4);
                            if (attackScopeFlags != 0) {
                                if (attackScopeFlags->isAllEnemiesAttack_0_1_ == 0) {
                                    if (attackScopeFlags->isGroupAttack_0_0_ == 0) isHitFalloffApplied = 0;
                                }
                            }
                        }
                    } else {
                        isHitFalloffApplied = 0;
                    }
                }
                if (isHitFalloffApplied != 0) {
                    float falloffMultiplier = func_02074948((signed char)hitIndex);
                    damage = (int)((float)damage * falloffMultiplier);
                }
                if (appliedActionData->idWord_4_.id_0_0_ == 0x79) damage = (int)(0.8f * (float)damage);
            }
            if (isFollowUpHit != 0) {
                damage = CalculateFollowUpHitDamage_ov024_021e67c8(actionRunner, currentActorIndex, currentTargetIndex);
            } else if (isFinalHit != 0) {
                damage = CalculateFinalHitDamage_ov024_021e6948(actionRunner, currentTargetIndex, firstHitDamage, (targetCount - 1));
            } else {
                damage = CalculateFinalDamage_ov024_021e6a90(actionRunner, currentActorIndex, currentTargetIndex, appliedActionData, (unsigned short)damage);
            }
            if (appliedActionData->idWord_4_.id_0_0_ == 0x79 && actionRunner->hitIndex_18_ != (targetCount - 1) && damage > 0) {
                if (firstHitDamage <= 0) firstHitDamage = damage;
            }
            isHit = 1;
            if (actionRunner->pTarget_c_->flags_1c_.unknown_0_1_ != 0 || actionRunner->pTarget_c_->flags_1c_.unknown_0_2_ != 0) {
                isHit = 0;
                damage = 0;
                func_ov000_0215cd80(actionRunner->pBattle_10_);
                void* party = GetParty_02010828((GameState*)(Struct_0203d028_2*)GameState::GetInstance());
                if (actionRunner->pTarget_c_->flags_1c_.unknown_0_2_ != 0) {
                    if (IsInParty_02086ef0((Party_02048150*)party, currentTargetIndex) != 0) {
                        IncrementQuestBattleCounter_ov000_0215a8d4((unsigned char*)actionRunner->pBattle_10_, 6);
                    }
                }
            }
        } else {
            if (actionRunner->isOriginalActor_76_ != 0 && (appliedActionData->flags_10_ & 0x2000) != 0) {
                struct Struct_ov024_021eb5d0_12* missedActor = (struct Struct_ov024_021eb5d0_12*)GetCombatantByID((int)actionRunner->pBattle_10_, currentActorIndex);
                if (missedActor != 0) {
                    if (HasTension_ov024_021da998((Struct_ov024_021da670_6*)missedActor) != 0 ||
                        HasSuperHighTension_ov024_021dd260((Struct_ov024_021dd028_5*)missedActor) != 0) {
                        actionRunner->spentTension_47_ = 1;
                        if (HasSuperHighTension_ov024_021dd260((Struct_ov024_021dd028_5*)missedActor) != 0) actionRunner->spentTension_47_ = 2;
                    }
                }
            }
            func_ov000_0215cd80(actionRunner->pBattle_10_);
        }
        actionRunner->isEffectApplied_75_ = 1;
        struct Struct_ov024_021eb5d0_6* result = (actionRunner->*data_ov024_021ff508[effectType])(currentActorIndex, currentTargetIndex, appliedActionData, damage, &damageState.flags_4_, isHit);
        if (result != 0) {
            int outcomeFlagIndex = 0;
            int outcomeMessageId = 0;
            if (actionRunner->pTarget_c_->flags_1c_.unknown_0_2_) { outcomeFlagIndex = 6; outcomeMessageId = 0x96; }
            if (actionRunner->pTarget_c_->flags_1c_.isKnightWatchProtected_0_6_) { outcomeFlagIndex = 0xc; outcomeMessageId = 0x255; }
            if (actionRunner->pTarget_c_->flags_1c_.unknown_0_1_) { outcomeFlagIndex = 5; outcomeMessageId = 0x97; }
            if (actionRunner->pTarget_c_->flags_1c_.unknown_0_4_) { outcomeFlagIndex = 0xa; outcomeMessageId = 0x1b9; }
            if (actionRunner->pTarget_c_->flags_1c_.unknown_0_5_) { outcomeFlagIndex = 0x26; outcomeMessageId = 0x24d; }
            if (actionRunner->pTarget_c_->flags_1c_.unknown_0_3_) { outcomeFlagIndex = 9; outcomeMessageId = 0x2b; }
            if (outcomeFlagIndex > 0) SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, result, outcomeFlagIndex);
            if (outcomeMessageId > 0) AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, (unsigned short)outcomeMessageId);
            AppendTargetResult_ov000_0215ffc4(actionRunner->pTarget_c_, result, 0);
            actionRunner->pBattle_10_->resultCount_8e02_ = actionRunner->pBattle_10_->resultCount_8e02_ + 1;
            targetDamage = targetDamage + damage;
            actionRunner->hasTargetResult_74_ = 1;
            if (isCounterattack == 0) totalDamage = totalDamage + damage;
        }
        if (targetDamage > 0 && isCounterattack == 0) {
            struct Struct_ov024_021eb5d0_12* damagedTarget = (struct Struct_ov024_021eb5d0_12*)GetCombatantByID((int)actionRunner->pBattle_10_, currentTargetIndex);
            if (damagedTarget != 0) {
                if (appliedActionData->unknown_18_.effectType_0_5_ == 1 || appliedActionData->unknown_18_.effectType_0_5_ == 0x23) {
                    if ((damagedTarget->pCurrentStats_138_->statusFlags_14_ & 0x10000000) != 0) damagedTarget->pCurrentStats_138_->unknown_22_ = damagedTarget->pCurrentStats_138_->unknown_22_ | 0x4000;
                }
            }
            int absorbedMP = 0;
            if (appliedActionData->idWord_4_.id_0_0_ == 1 || appliedActionData->idWord_4_.id_0_0_ == 2) {
                absorbedMP = RollMPAbsorption_ov000_021573a8(actionRunner->pBattle_10_, actorIndex, currentTargetIndex, targetDamage);
                if (absorbedMP > 0) {
                    struct Struct_ov024_021eb5d0_12* absorbTarget = (struct Struct_ov024_021eb5d0_12*)GetCombatantByID((int)actionRunner->pBattle_10_, currentTargetIndex);
                    int targetMPLeft = 0;
                    if (absorbTarget != 0) {
                        if (!IN_RANGE_021eb5d0(currentTargetIndex)) {
                            if (absorbTarget->pCurrentStats_138_->currMP_2_ < 0xff) targetMPLeft = ReduceCombatantMP_ov000_0215a124(actionRunner->pBattle_10_, currentTargetIndex, absorbedMP);
                        } else {
                            targetMPLeft = ReduceCombatantMP_ov000_0215a124(actionRunner->pBattle_10_, currentTargetIndex, absorbedMP);
                        }
                    }
                    struct Struct_ov024_021eb5d0_6* absorbResult = GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
                    if (absorbResult != 0) {
                        struct Struct_ov024_021eb5d0_12* absorbedCombatant = (struct Struct_ov024_021eb5d0_12*)GetCombatantByID((int)actionRunner->pBattle_10_, currentTargetIndex);
                        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, absorbResult, 1);
                        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, absorbResult, 0x2a);
                        SetActionResult_ov000_0215ccbc(
                            actionRunner->pBattle_10_, absorbResult, absorbedCombatant, absorbedMP, absorbedCombatant->pCurrentStats_138_->currHP_0_, targetMPLeft, absorbResult->resultFlags_0_, 0);
                        AppendTargetResult_ov000_0215ffc4(actionRunner->pTarget_c_, absorbResult, 1);
                        actionRunner->pBattle_10_->resultCount_8e02_ = actionRunner->pBattle_10_->resultCount_8e02_ + 1;
                        if (actionRunner->pDefeatResult_68_ != 0) {
                            absorbResult->pMessages_8_ = actionRunner->pDefeatResult_68_->pMessages_8_;
                            absorbResult->messageCount_1f_ = actionRunner->pDefeatResult_68_->messageCount_1f_;
                            actionRunner->pDefeatResult_68_->pMessages_8_ = 0;
                            actionRunner->pDefeatResult_68_->messageCount_1f_ = 0;
                            actionRunner->pDefeatResult_68_ = absorbResult;
                        }
                    }
                    struct Struct_ov024_021eb5d0_8* firstTargetResult = GetTargetResult_ov000_0215fff4(actionRunner->pTarget_c_, 0, 0);
                    if (firstTargetResult != 0) firstTargetResult->currMP_10_ = targetMPLeft;
                }
            }
            if (actionRunner->isRecoveryAllowed_70_ != 0) {
                int recoveryMessageId = func_ov000_02157288(actionRunner->pBattle_10_, currentTargetIndex, appliedActionData);
                if (recoveryMessageId > 0) {
                    struct Struct_ov024_021eb5d0_6* recoveryResult = GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
                    if (recoveryResult != 0) {
                        struct Struct_ov024_021eb5d0_12* recoveredCombatant = (struct Struct_ov024_021eb5d0_12*)GetCombatantByID((int)actionRunner->pBattle_10_, currentTargetIndex);
                        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, recoveryResult, 0x10);
                        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, recoveryResult, 0x19);
                        SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_, recoveryResult, recoveredCombatant, 0, 0, 0);
                        AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, recoveryResult, (unsigned short)recoveryMessageId);
                        AppendTargetResult_ov000_0215ffc4(actionRunner->pTarget_c_, recoveryResult, 1);
                        actionRunner->pBattle_10_->resultCount_8e02_ = actionRunner->pBattle_10_->resultCount_8e02_ + 1;
                        func_ov024_021eb4e4((Struct_ov024_021da9e0_4*)actionRunner, (int)actionRunner->pTarget_c_);
                    }
                }
            }
            if (absorbedMP > 0 && currentTargetIndex != actorIndex) {
                GetCombatantByID((int)actionRunner->pBattle_10_, currentTargetIndex);
                struct Struct_ov024_021eb5d0_12* absorbingActor = (struct Struct_ov024_021eb5d0_12*)GetCombatantByID((int)actionRunner->pBattle_10_, actorIndex);
                restoredMP = 0;
                short actorMPLeft = RestoreCombatantMP_ov000_0215a1d4(actionRunner->pBattle_10_, actorIndex, absorbedMP, &restoredMP);
                action->pFirstActor_10_->currMP_24_ = actorMPLeft;
                if (!IN_RANGE_021eb5d0(actorIndex)) {
                    if (absorbingActor->pCurrentStats_138_->currMP_2_ >= 0xff) restoredMP = absorbedMP;
                }
                if (restoredMP > 0) {
                    unsigned short mpRestoreMessageId = SelectPartyOrEnemyMessage_ov024_021da644(actorIndex, 0x25f, 0x238);
                    struct Struct_ov024_021eb5d0_6* mpRestoreResult = GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
                    if (mpRestoreResult != 0) {
                        AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, mpRestoreResult, (unsigned short)mpRestoreMessageId);
                        mpRestoreFlags = 0;
                        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &mpRestoreFlags, 0x22);
                        SetActionResult_ov000_0215ccbc(
                            actionRunner->pBattle_10_, mpRestoreResult, absorbingActor, -restoredMP, absorbingActor->pCurrentStats_138_->currHP_0_, actorMPLeft, mpRestoreFlags, 0);
                        AppendActorResult_ov000_0215fe84(actionRunner->pActor_8_, mpRestoreResult, 5);
                        actionRunner->pActor_8_->drainedCombatantIndex_1c_ = currentTargetIndex;
                        actionRunner->pActor_8_->unknown_1e_ = 0;
                        actionRunner->pBattle_10_->resultCount_8e02_ = actionRunner->pBattle_10_->resultCount_8e02_ + 1;
                    }
                }
            }
            if (isCounterattack == 0) ApplyWeaponAddedEffects_ov024_021e4c04(actionRunner, actorIndex, currentTargetIndex, actionData, targetDamage);
        }
        if (isCounterattack == 0 && actionRunner->isTargetCovered_79_ == 0) func_ov024_021e556c(actionRunner, actorIndex, currentTargetIndex, actionData, targetDamage);
        if (actionRunner->hasTargetResult_74_ != 0 && actionRunner->unknown_6f_ != 0) {
            AppendActionTarget_ov000_021600cc((BattleAction_ov000_0215767c_5*)action, (ActionTarget_ov000_0215767c_4*)actionRunner->pTarget_c_);
            actionRunner->pBattle_10_->targetCount_8e01_ = actionRunner->pBattle_10_->targetCount_8e01_ + 1;
        }
        if (IN_RANGE_021eb5d0(currentTargetIndex)) {
            struct Struct_ov024_021eb5d0_12* targetMember = (struct Struct_ov024_021eb5d0_12*)(void*)GetPartyMemberBaseByIndex_0200ff1c((GameState*)gameState, currentTargetIndex);
            if (targetMember != 0 && func_ov024_021eb1ec(actionRunner, currentTargetIndex) != 0) {
                int coupDeGraceDamage = targetDamage;
                if (actionData->unknown_18_.effectType_0_5_ != 1 && actionData->unknown_18_.effectType_0_5_ != 0x23) coupDeGraceDamage = 0;
                int targetCoupDeGraceRoll = NextRandomMax((Random*)actionRunner->pBattle_10_, 0x64);
                unsigned int readyMemberCount = func_ov024_021eb2b4(actionRunner) & 0xff;
                if (readyMemberCount >= 4) readyMemberCount = 3;
                float readyCountMultiplier = data_ov024_021fe738[readyMemberCount];
                int targetCoupDeGraceChance = (int)(readyCountMultiplier * (float)(unsigned int)(func_ov024_021eb344(actionRunner, currentTargetIndex, coupDeGraceDamage) + actionData->unknown_2c_.coupDeGraceChanceBonus_2_4_));
                if (GetUnwinnableBattleKind_ov000_0215fc60((char*)actionRunner->pBattle_10_) != 0) targetCoupDeGraceChance = 0;
                if (targetCoupDeGraceRoll < targetCoupDeGraceChance) {
                    targetMember->pCurrentStats_138_->unknown_3b_.unknown_0_3_ = 1;
                    func_ov024_021eb3e0(actionRunner, currentTargetIndex);
                    QueueSuperHighTensionOrCoupDeGraceAction_ov000_0215af54(actionRunner->pBattle_10_, currentTargetIndex, 1);
                }
            }
        }
        if (!IN_RANGE_021eb5d0(actorIndex)) continue;
        if (IN_RANGE_021eb5d0(currentTargetIndex)) continue;
        struct Struct_ov024_021eb5d0_12* attackedEnemy = (struct Struct_ov024_021eb5d0_12*)GetCombatantByID((int)actionRunner->pBattle_10_, currentTargetIndex);
        if (attackedEnemy == 0) continue;
        func_0208978c((Struct_0208978c*)attackedEnemy->pCurrentStats_138_, actorIndex);
        if (actionData->unknown_18_.actionType_1_4_ == 2) attackedEnemy->pCurrentStats_138_->unknown_3c_.unknown_0_1_ = 1;
    }
    if (IN_RANGE_021eb5d0(actorIndex)) {
        enemyIndices = data_ov024_021fe788;
        int enemyCount = CollectEnemyCombatantIndices_ov000_0215eb1c(actionRunner->pBattle_10_, enemyIndices.combatantIndices_0_, 8, 1);
        for (int i = 0; i < enemyCount; i++) {
            unsigned char isEnraged = 0;
            if (actionData->unknown_1c_.unknown_2_3_ == 5) {
                if (TryEnrageEnemy_ov024_021eb08c(actionRunner, actorIndex, enemyIndices.combatantIndices_0_[i], 0x13) != 0) isEnraged = 1;
            }
            if (actionData->unknown_1c_.unknown_2_3_ == 0xc) {
                if (TryEnrageEnemy_ov024_021eb08c(actionRunner, actorIndex, enemyIndices.combatantIndices_0_[i], 0x14) != 0) isEnraged = 1;
            }
            if ((action->flags_a_ & 1) != 0) {
                if (TryEnrageEnemy_ov024_021eb08c(actionRunner, actorIndex, enemyIndices.combatantIndices_0_[i], 0x18) != 0) isEnraged = 1;
            }
            if (isEnraged != 0) QueueRageAction_ov000_0215a908(actionRunner->pBattle_10_, enemyIndices.combatantIndices_0_[i]);
        }
    }
    if (GetCombatantByID((int)actionRunner->pBattle_10_, actorIndex) != 0 && IsCombatantIncapacitated_ov000_02155f9c(actionRunner->pBattle_10_, actorIndex, 0) == 0) {
        if (hasCounterattack == 0) {
            func_ov024_021e6060(actionRunner, actorIndex, actionData, totalDamage);
            func_ov024_021e6104(actionRunner, actorIndex, actionData);
        }
        ReturnDamageToActor_ov024_021e62cc(actionRunner, actorIndex, actionData);
    }
    if (IN_RANGE_021eb5d0(actorIndex)) {
        remainingEnemyIndices = data_ov024_021fe718;
        int remainingEnemyCount = CollectEnemyCombatantIndices_ov000_0215eb1c(actionRunner->pBattle_10_, remainingEnemyIndices.combatantIndices_0_, 8, 1);
        struct Struct_ov024_021eb5d0_12* actorMember = (struct Struct_ov024_021eb5d0_12*)(void*)GetPartyMemberBaseByIndex_0200ff1c((GameState*)gameState, actorIndex);
        if (actorMember != 0 && remainingEnemyCount > 0 && func_ov024_021eb1ec(actionRunner, actorIndex) != 0) {
            int actorCoupDeGraceRoll = NextRandomMax((Random*)actionRunner->pBattle_10_, 0x64);
            unsigned int actorReadyMemberCount = func_ov024_021eb2b4(actionRunner) & 0xff;
            if (actorReadyMemberCount >= 4) actorReadyMemberCount = 3;
            float actorReadyCountMultiplier = data_ov024_021fe738[actorReadyMemberCount];
            int equipmentChanceBonus = func_02085038((char*)actorMember->pPartyMemberData_150_);
            int baseCoupDeGraceChance = func_ov000_02159d24(actionRunner->pBattle_10_, actorIndex) + actionData->unknown_2c_.coupDeGraceChanceBonus_2_4_;
            int actorCoupDeGraceChance = (int)(actorReadyCountMultiplier * (float)(unsigned int)(baseCoupDeGraceChance + equipmentChanceBonus));
            if (GetUnwinnableBattleKind_ov000_0215fc60((char*)actionRunner->pBattle_10_) != 0) actorCoupDeGraceChance = 0;
            if (actorCoupDeGraceRoll < actorCoupDeGraceChance) {
                actorMember->pCurrentStats_138_->unknown_3b_.unknown_0_3_ = 1;
                func_ov024_021eb3e0(actionRunner, actorIndex);
                QueueSuperHighTensionOrCoupDeGraceAction_ov000_0215af54(actionRunner->pBattle_10_, actorIndex, 1);
            }
        }
    }
    if (func_ov024_021eb47c(actionRunner, actionData->idWord_4_.id_0_0_) != 0) {
        struct Struct_ov024_021eb5d0_12* coupDeGraceUser = (struct Struct_ov024_021eb5d0_12*)GetCombatantByID((int)actionRunner->pBattle_10_, actorIndex);
        if (coupDeGraceUser != 0) coupDeGraceUser->pCurrentStats_138_->unknown_3b_.unknown_0_3_ = 0;
    }
    if (func_ov000_02159c58(actionRunner->pBattle_10_, (unsigned short)actionData->idWord_4_.id_0_0_) != 0) {
        for (int i = 0; i < action->actorCount_8_; i++) {
            struct Struct_ov024_021eb5d0_7* joiningActor = GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, i);
            if (joiningActor != 0) {
                struct Struct_ov024_021eb5d0_12* joiningCombatant = (struct Struct_ov024_021eb5d0_12*)GetCombatantByID((int)actionRunner->pBattle_10_, joiningActor->combatantIndex_20_);
                if (joiningCombatant != 0) {
                    joiningCombatant->pCurrentStats_138_->unknown_3b_.unknown_0_2_ = 1;
                    joiningCombatant->pCurrentStats_138_->unknown_3b_.unknown_0_3_ = 0;
                }
            }
        }
    }
    if (actionRunner->spentTension_47_ != 0) {
        struct Struct_ov024_021eb5d0_12* tensionSpender = (struct Struct_ov024_021eb5d0_12*)GetCombatantByID((int)actionRunner->pBattle_10_, actorIndex);
        if (tensionSpender != 0) {
            if (IsDead_02010088((Struct_02010088*)tensionSpender) == 0 &&
                HasLeftBattle_ov024_021e6798((GameObject*)tensionSpender) == 0) {
                struct Struct_ov024_021eb5d0_6* tensionLossResult = GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
                if (tensionLossResult != 0) {
                    AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, tensionLossResult, (unsigned short)0x1f1);
                    tensionLossFlags = 0;
                    if (actionRunner->spentTension_47_ > 1) SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &tensionLossFlags, 8);
                    SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_, tensionLossResult, tensionSpender, 0, tensionLossFlags, 0);
                    AppendActorResult_ov000_0215fe84(action->pFirstActor_10_, tensionLossResult, 1);
                    actionRunner->pBattle_10_->resultCount_8e02_ = actionRunner->pBattle_10_->resultCount_8e02_ + 1;
                }
            }
            ClearSuperHighTension_020881ac(tensionSpender->pCurrentStats_138_);
            ClearTension_02088234(tensionSpender->pCurrentStats_138_);
        }
    }
    if (actionRunner->hasActionMessage_6e_ == 0) {
        func_ov024_021e80e4(actionRunner, action, actionData, (damageState.flags_4_ & 2) != 0, hasCounterattack, messageActionData);
    }
    action->messageId_18_ = func_ov024_021e99d8(actionRunner, action, actionData);
    if ((action->flags_a_ & 1) != 0) {
        action->criticalMessageId_22_ = SelectPartyOrEnemyMessage_ov024_021da644(action->pFirstActor_10_->combatantIndex_20_, actionData->unknown_28_.partyCriticalMessageId_2_4_, actionData->unknown_2c_.enemyCriticalMessageId_0_0_);
    }
    if ((action->flags_a_ & 0x20) != 0) {
        action->redirectedCriticalMessageId_24_ = SelectPartyOrEnemyMessage_ov024_021da644(redirectedCriticalActorIndex, messageActionData->unknown_28_.partyCriticalMessageId_2_4_, messageActionData->unknown_2c_.enemyCriticalMessageId_0_0_);
    }
    if ((action->flags_a_ & 0x40) != 0) {
        action->redirectedCriticalMessageId_24_ = SelectPartyOrEnemyMessage_ov024_021da644(redirectedCriticalActorIndex, messageActionData->unknown_28_.partyCriticalMessageId_2_4_, messageActionData->unknown_2c_.enemyCriticalMessageId_0_0_);
    }
    struct Struct_ov024_021eb5d0_12* firstActor = (struct Struct_ov024_021eb5d0_12*)GetCombatantByID((int)actionRunner->pBattle_10_, action->pFirstActor_10_->combatantIndex_20_);
    if (firstActor != 0) {
        if (actionRunner->isMPCharged_6d_ == 0 && isMPSpent != 0) {
            short savedMP = actionRunner->pBattle_10_->savedActorMP_8e54_;
            if (savedMP > 0) firstActor->pCurrentStats_138_->currMP_2_ = savedMP;
        }
        for (int i = 0; i < action->actorCount_8_; i++) {
            struct Struct_ov024_021eb5d0_7* resultActor = GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, i);
            if (resultActor != 0) {
                struct Struct_ov024_021eb5d0_12* resultCombatant = (struct Struct_ov024_021eb5d0_12*)GetCombatantByID((int)actionRunner->pBattle_10_, resultActor->combatantIndex_20_);
                if (resultCombatant != 0) {
                    resultActor->currHP_22_ = resultCombatant->pCurrentStats_138_->currHP_0_;
                    resultActor->currMP_24_ = resultCombatant->pCurrentStats_138_->currMP_2_;
                }
            }
        }
    }
    if (!IN_RANGE_021eb5d0((unsigned short)action->pFirstActor_10_->combatantIndex_20_)) return;
    if (actionData->unknown_18_.actionType_1_4_ != 3) return;
    unsigned char isItemUsed = 1;
    if (actionData->unknown_8_.targetSide_1_0_ != 1 && actionRunner->successCount_14_ <= 0) isItemUsed = 0;
    if (isItemUsed == 0) return;
    char* battleUIBytes = GetBattleUI_ov000_02160f08(GetBattleScene_ov000_02160130());
    int userIndex = (unsigned short)action->pFirstActor_10_->combatantIndex_20_;
    struct Struct_ov024_021eb5d0_16* panel;
    if (IN_RANGE_021eb5d0(userIndex)) {
        for (int i = 0; i < 4; i++) {
            if (userIndex == *(int*)(battleUIBytes + i * WORK_STRIDE_021eb5d0 + 0x9a4)) {
                panel = (struct Struct_ov024_021eb5d0_16*)(battleUIBytes + 0x158 + 0x800 + i * WORK_STRIDE_021eb5d0);
                goto found;
            }
        }
    }
    panel = 0;
found:
    battleUIBytes = battleUIBytes + 0xd0;
    if (battleUIBytes == 0) return;
    if (ConsumeBattleItem_020ddb38(userIndex, panel->selectedItemIndex_22_, panel, actionRunner->pBattle_10_) != 2) return;
    if (IsProtagonistOrProtagonistCompanion_ov000_0215fd24((int)actionRunner->pBattle_10_, action->pFirstActor_10_->combatantIndex_20_) != 0) {
        SendPartyMemberEquippedItems_ov017_021c3fb4(action->pFirstActor_10_->combatantIndex_20_, 1);
    }
    struct Struct_ov024_021eb5d0_6* breakResult = GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
    struct Struct_ov024_021eb5d0_12* itemUser = (struct Struct_ov024_021eb5d0_12*)GetCombatantByID((int)actionRunner->pBattle_10_, action->pFirstActor_10_->combatantIndex_20_);
    if (breakResult == 0 || itemUser == 0) return;
    AddCombatantMessageResult_ov000_021584e8(actionRunner->pBattle_10_, breakResult, itemUser, action->pFirstActor_10_, 0x258, 0);
    CalculatePartyMemberStats_02083e28(itemUser->pPartyMemberData_150_, 0);
    ApplyCombatantBuffs((int)actionRunner->pBattle_10_, action->pFirstActor_10_->combatantIndex_20_);
}
