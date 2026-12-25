#include "Resource/ActionDataTables.h"
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

struct Struct_ov025_021ed634 { char unknown_0_[0xc]; short amount_c_; };
struct Struct_ov000_02159f7c;
struct Struct_020e4e38;
struct PartyMember_02054000;
struct MessageWindow_020465c0;

struct BattleAction_ov000_0215440c {
    unsigned short unknown_0_;
    short unknown_2_;
    char unknown_4_[2];
    short messageCombatantIndex_6_;
    char unknown_8_;
    unsigned char targetCount_9_;
};
struct BattleAction_ov000_0215440c_2;
struct Struct_ov000_0215440c_5 {
    char unknown_0_[0xe];
    short combatantIndex_e_;
    char unknown_10_[8];
    unsigned char resultCount_18_;
    char unknown_19_[4];
    unsigned char isCounterattack_1d_0_ : 1;
};
struct Struct_ov000_0215440c_4 {
    char unknown_0_[0x18];
    float experienceMultiplier_18_;
    char unknown_1c_[4];
    unsigned short combatantIndex_20_;
};
struct Struct_ov025_021ebb90 {
    char unknown_0_[0x18];
    unsigned int unknown_18_0_ : 5;
    unsigned int effect_18_5_ : 7;
};
struct Struct_ov025_021ed634_5 { char unknown_0_[0xc]; short currHP_c_; };
struct Struct_ov025_021ed634_6 { char unknown_0_[0x2c]; short itemId_2c_; };
struct Struct_ov025_021ed634_7 { char unknown_0_[0x18]; short itemId_18_; };
struct Struct_ov025_021ed634_8 { char unknown_0_[0x138]; unsigned char* pCurrentStats_138_; char unknown_13c_[0xc]; char* pMonsterBattleData_148_; char unknown_14c_[0x41]; unsigned char nameSuffixIndex_18d_; };

struct Struct_ov025_021e9fc4 {
    unsigned short messageIds_0_[16];
    short targetIndices_20_[16];
    short actorIndices_40_[16];
    short serials_60_[16];
    unsigned short waitTimes_80_[16];
    unsigned char messageKinds_a0_[16];
    Struct_ov025_021ed634* pResults_b0_[16];
    int amounts_f0_[16];
    char unknown_130_[0x24];
    short currentSerial_154_;
    char unknown_156_[2];
    int pCurrentResult_158_;
    char unknown_15c_[2];
    unsigned short isMessageShown_15e_;
    unsigned short remainingWaitTime_160_;
    unsigned short defaultWaitTime_162_;
    BattleAction_ov000_0215440c* pAction_164_;
    void* pMessageStrings_168_;
    char unknown_16c_[0x40];
    unsigned short itemId_1ac_;
};

struct Struct_ov025_021ed634_2 {
    int pActorNoun_0_;
    int unknown_4_;
    int pActionNoun_8_;
    int unknown_c_;
    int pTargetNoun_10_;
    int unknown_14_;
    int pItemOrActionNoun_18_;
    int unknown_1c_;
    int pEnemyTargetNoun_20_;
};
struct Struct_ov025_021ed634_3 { void* pSingularText_0_; void* pPluralText_4_; int unknown_8_; };
struct Struct_ov025_021ef020 { short combatantIndices_0_[16]; };
struct Struct_ov025_021ed634_4 {
    unsigned char unknown_0_[0x30];
    unsigned char inBattleCount_30_;
    unsigned char aliveCount_31_;
};

extern Struct_ov025_021ef020 data_ov025_021ef040;
extern Struct_ov025_021ef020 data_ov025_021ef060;
extern Struct_ov025_021ef020 data_ov025_021ef020;

extern "C" int IsBattleMessageQueueIdle_ov025_021ed2f4(void* messageQueue);
extern "C" void* GetMessageWindow_020421a0(void);
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" ARM void* __clear(void* arg0, int arg1);
extern "C" void func_ov025_021ed1f0(void* arg0);
extern "C" Struct_ov000_0215440c_4* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2* action, int index);
extern "C" Struct_ov000_0215440c_5* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c* action, int index);
extern "C" void func_ov025_021ed2a0(char* arg0);
extern "C" void* GetTargetResult_ov000_0215fff4(void* target, int index, int listIndex);
extern "C" short GetLatestTargetCombatantIndex_ov000_0215ffa0(void* entry);
extern "C" void* GetBattle_ov017_021b8470(void* battleManager);
extern "C" int func_ov000_02159f7c(void* arg0, Struct_ov000_02159f7c* arg1);
extern "C" int HasActionResultFlag_ov000_0215fd90(void* result, int flagIndex);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0* window, int index, int number);
extern "C" void InitPartyMemberNoun_020e4bf4(void* noun, int partyMemberIndex);
class GameObject;
extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState* gameState, int index);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" void InitEnemyNoun_020e4ce8(void* noun, void* enemy, int arg2);
extern "C" void func_02046504(char* arg0, char* arg1);
extern "C" void SetMessageActorIndex_020464dc(void*, signed char);
extern "C" void func_0204653c(void* arg0, char* arg1);
extern "C" int func_ov000_0215fb9c(int arg0, unsigned short arg1);
extern "C" void BuildEnemyName_020488ec(char* enemy);
extern "C" void func_02046558(void* arg0, char* arg1);
extern "C" Struct_ov025_021ebb90* FindActionData_02079e2c(char* actionTables, int actionId);
extern "C" void SetActionNoun_020e4e38(void* noun, Struct_020e4e38* actionData);
extern "C" void func_02046520(char* arg0, char* arg1);
extern "C" void* GetBattleScene_ov000_02160130(void);
extern "C" char* GetBattleUI_ov000_02160f08(void* battleScene);
extern "C" void* FindPartyMemberPanel_ov025_021dafd0(char* battleUI, int memberIndex);
extern "C" Struct_ov025_021ed634_7* GetEquippedWeaponItemData_02054000(PartyMember_02054000* gameObject);
extern "C" void InitNoun_020e46c4(void* noun);
extern "C" void func_020dcf7c(int arg0, void* arg1);
extern "C" unsigned char GetPartyOrder_020114ec(char*, void*);
extern "C" void* func_ov017_021b8478(void* arg0);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);
extern "C" char* GetBattleMessageString_ov000_0216fcfc(void* messageStrings, int messageId);
extern "C" unsigned int strlen(const char* arg0);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
#if !defined(jpn)
extern "C" void StartMessage_0204500c(void* window, char* text, int arg2, int arg3);
#endif
extern "C" void SetMessageWindowRect_02042b98(void* window, int x, int y, int width, int height);

#if defined(jpn)
extern "C" void func_020464e8(char*, char*);
extern "C" void func_02047410(void*, int);
extern "C" int func_ov025_021ed5a4(int, char*);
extern "C" void* GetPanelSpell_ov000_02171674(void*, int);
extern "C" void* GetPanelAbility_ov000_0217199c(void*, int);
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
extern "C" void func_020474a8(void*, int, char*, char*);
extern "C" void StartMessage_0204500c(void*, char*, int);
extern "C" void SetMessageWindowRect_02042b98(void*, int, int, int, int);
extern "C" char* strcpy(char*, const char*);
extern "C" char* strcat(char*, const char*);
extern char data_ov025_021efbfc[];
#endif

#if defined(jpn)
#define COPY_FIELD func_02046520
#define STATE_OFFSET 0x870
#else
#define COPY_FIELD func_0204653c
#define STATE_OFFSET 0x9a0
#endif

static inline int inline_ov025_021ed634(int arg0) { return arg0 >= 0 && arg0 <= 3; }
static inline int inline_ov025_021ed634_2(short arg0) { return arg0 >= 0 && arg0 <= 3; }
static inline int inline_ov025_021ed634_3(unsigned short arg0) { return arg0 >= 0 && arg0 <= 3; }

// USA: UpdateBattleMessageQueue_ov025_021ed634
extern "C" ARM void UpdateBattleMessageQueue_ov025_021ed634(Struct_ov025_021e9fc4* messageQueue) {
    if (IsBattleMessageQueueIdle_ov025_021ed2f4(messageQueue) != 0) return;
    if (messageQueue->pAction_164_ == 0) return;
    GameState* gameState = GameState::GetInstance();
    char* messageWindow = (char*)GetMessageWindow_020421a0();
#if defined(jpn)

#else
    ClearMessageParams_02046380(messageWindow);
#endif
#if defined(jpn)
    char var2[0x100];
    char formattedText[0x100];
    Struct_ov025_021ef020 damagedTargets;
    Struct_ov025_021ef020 noDamageTargets;
    Struct_ov025_021ef020 defeatedTargets;
    char var3[0x40];
    char var4[0x40];
    char var5[0x24];
    char emptyText[1];
#else
    char itemSingularText[0x80];
    char itemPluralText[0x80];
    char formattedText[0x100];
    char actorNoun[12];
    char targetNoun[12];
    char actionNoun[12];
    Struct_ov025_021ed634_3 itemNoun;
    Struct_ov025_021ef020 damagedTargets;
    Struct_ov025_021ef020 noDamageTargets;
    Struct_ov025_021ef020 defeatedTargets;
    char partyOrder[5];
    char emptyText[1];
#endif
    __clear(emptyText, 1);
    if (messageQueue->isMessageShown_15e_ == 0) {
        int messageKind = messageQueue->messageKinds_a0_[0];
        int messageId = messageQueue->messageIds_0_[0];
        int targetIndex = messageQueue->targetIndices_20_[0];
        Struct_ov025_021ed634* queuedResult = messageQueue->pResults_b0_[0];
        short serial = messageQueue->serials_60_[0];
#if defined(jpn)
        int var23 = messageQueue->actorIndices_40_[0];
        int waitTime = messageQueue->waitTimes_80_[0];
#else
        int waitTime = messageQueue->waitTimes_80_[0];
        int actorIndex = messageQueue->actorIndices_40_[0];
#endif
        func_ov025_021ed1f0(messageQueue);
        if (messageId <= 0) return;
        Struct_ov000_0215440c_4* actor = GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)messageQueue->pAction_164_, 0);
        int isFound = 0;
        int amountTotal = 0;
        int healCount = 0;
        int healTotal = 0;
        int defeatedCount = 0;
        int isPartyTarget = inline_ov025_021ed634(targetIndex) ? 1 : 0;
        damagedTargets = data_ov025_021ef040;
        int targetCounts[2];
        targetCounts[0] = 0;
        noDamageTargets = data_ov025_021ef060;
        short combatantIndex;
        int noDamageCount = 0;
        int isQueuedResultUsed = 0;
        int targetCount = messageQueue->pAction_164_->targetCount_9_;
        if (messageQueue->pAction_164_->unknown_0_ == 0x61) {
            Struct_ov000_0215440c_5* target = GetActionTarget_ov000_021600f8(messageQueue->pAction_164_, 0);
            if (target != 0) {
                if (target->isCounterattack_1d_0_ == 0) isQueuedResultUsed = 1;
            }
        }
        if (isQueuedResultUsed != 0 || messageQueue->pAction_164_->unknown_0_ == 0x1b) {
            if (queuedResult != 0) amountTotal = queuedResult->amount_c_;
        } else if (messageId == 0x172) {
            amountTotal = messageQueue->amounts_f0_[0];
            func_ov025_021ed2a0((char*)messageQueue);
        } else if (messageQueue->pAction_164_->unknown_0_ == 0x3a6) {
            for (int i = 0; i < messageQueue->pAction_164_->targetCount_9_; i++) {
                Struct_ov000_0215440c_5* target = GetActionTarget_ov000_021600f8(messageQueue->pAction_164_, i);
                if (target != 0 && target->combatantIndex_e_ == targetIndex) {
                    for (int j = 0; j < target->resultCount_18_; j++) {
                        Struct_ov025_021ed634* result = (Struct_ov025_021ed634*)GetTargetResult_ov000_0215fff4(target, j, 0);
                        if (result != 0 && result->amount_c_ >= 0) {
                            amountTotal = result->amount_c_;
                            isFound++;
                            break;
                        }
                    }
                    if (isFound != 0) break;
                }
            }
        } else if (messageKind == 3) {
            if (queuedResult != 0) {
                int amount = queuedResult->amount_c_;
                if (amount >= 0) { if (amount > 0) amountTotal += amount; }
                else { healTotal -= amount; healCount++; }
            }
        } else {
            defeatedTargets = data_ov025_021ef020;
            targetCounts[1] = 0;
            for (int i = 0; i < messageQueue->pAction_164_->targetCount_9_; i++) {
                Struct_ov000_0215440c_5* target = GetActionTarget_ov000_021600f8(messageQueue->pAction_164_, i);
                if (target == 0) continue;
                combatantIndex = GetLatestTargetCombatantIndex_ov000_0215ffa0(target);
                if (inline_ov025_021ed634_2(combatantIndex) != 0) {
                    if (isPartyTarget == 0) continue;
                }
                if (inline_ov025_021ed634_2(combatantIndex) == 0) {
                    if (isPartyTarget != 0) continue;
                }
                for (int j = 0; j < target->resultCount_18_; j++) {
                    Struct_ov025_021ed634* result = (Struct_ov025_021ed634*)GetTargetResult_ov000_0215fff4(target, j, 0);
                    if (result == 0) continue;
                    int amount = result->amount_c_;
                    if (amount >= 0) { if (amount > 0) amountTotal += amount; }
                    else { healTotal -= amount; healCount++; }
                    void* battle = GetBattle_ov017_021b8470(GetGameResources()->unknown_ptr_3718);
                    if (result->amount_c_ > 0) {
                        int isListed = 0;
                        for (int k = 0; k < targetCounts[0]; k++) {
                            if (combatantIndex == damagedTargets.combatantIndices_0_[k]) { isListed = 1; break; }
                        }
                        if (isListed == 0) { damagedTargets.combatantIndices_0_[targetCounts[0]] = combatantIndex; targetCounts[0]++; }
                    } else {
                        if (func_ov000_02159f7c(battle, (Struct_ov000_02159f7c*)result) != 0 || HasActionResultFlag_ov000_0215fd90(result, 4) != 0) {
                            int isListed = 0;
                            for (int k = 0; k < noDamageCount; k++) {
                                if (combatantIndex == noDamageTargets.combatantIndices_0_[k]) { isListed = 1; break; }
                            }
                            if (isListed == 0) { noDamageTargets.combatantIndices_0_[noDamageCount] = combatantIndex; noDamageCount++; }
                        }
                    }
                    if (isPartyTarget == 0) {
                        if (HasActionResultFlag_ov000_0215fd90(result, 2) != 0) {
                            int isListed = 0;
                            for (int k = 0; k < targetCounts[1]; k++) {
                                if (combatantIndex == defeatedTargets.combatantIndices_0_[k]) { isListed = 1; break; }
                            }
                            if (isListed == 0) { defeatedTargets.combatantIndices_0_[targetCounts[1]] = combatantIndex; targetCounts[1]++; defeatedCount++; }
                        }
                    }
                }
            }
        }
        if (healCount > 0) {
            int number = healTotal / healCount;
            if (number == 0 && healTotal != 0) number = -1;
            #if defined(jpn)
func_02047410(messageWindow, number);
#else
SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, number);
#endif
        } else if (targetCounts[0] != 0) {
            int number = amountTotal / targetCounts[0];
            if ((unsigned int)(messageId - 0x261) <= 1) number = amountTotal;
            if (number == 0 && amountTotal != 0) number = 1;
            #if defined(jpn)
func_02047410(messageWindow, number);
#else
SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, number);
#endif
        } else {
            #if defined(jpn)
func_02047410(messageWindow, amountTotal);
#else
SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, amountTotal);
#endif
        }
        if (messageKind == 5) {
            targetIndex = damagedTargets.combatantIndices_0_[0];
            if (targetIndex < 0) {
                targetIndex = noDamageTargets.combatantIndices_0_[0];
                if (targetIndex < 0) {
                    Struct_ov000_0215440c_5* entry = GetActionTarget_ov000_021600f8(messageQueue->pAction_164_, 0);
                    if (entry != 0) targetIndex = GetLatestTargetCombatantIndex_ov000_0215ffa0(entry);
                }
            }
#if defined(jpn)
        }

#else
            if (inline_ov025_021ed634(targetIndex)) {
                InitPartyMemberNoun_020e4bf4(targetNoun, targetIndex);
            } else {
                GameObject* enemy = GetEnemyByIndex_0200fea4(gameState, targetIndex);
                if (enemy != 0) {
                    InitEnemyNoun_020e4ce8(targetNoun, enemy, 1);
                    ((Struct_ov025_021ed634_2*)messageWindow)->pEnemyTargetNoun_20_ = (int)targetNoun;
                }
            }
            ((Struct_ov025_021ed634_2*)messageWindow)->pTargetNoun_10_ = (int)targetNoun;
        }

#endif
#if defined(jpn)
        func_020464e8((char*)messageWindow, emptyText);
#else
        func_02046504((char*)messageWindow, emptyText);
#endif
#if defined(jpn)
        if (var23 < 0) {
            if (actor != 0) var23 = actor->combatantIndex_20_;
        }
        if (var23 >= 0) {
            if (func_ov025_021ed5a4(var23, var3)) func_020464e8((char*)messageWindow, var3);
            SetMessageActorIndex_020464dc(messageWindow, (signed char)var23);
        }

#else
        if (actorIndex < 0) {
            if (actor != 0) actorIndex = actor->combatantIndex_20_;
            int isPartyActor = inline_ov025_021ed634(actorIndex) ? 1 : 0;
            if (isPartyActor != 0) {
                InitPartyMemberNoun_020e4bf4(actorNoun, actorIndex);
                ((Struct_ov025_021ed634_2*)messageWindow)->pActorNoun_0_ = (int)actorNoun;
            } else {
                GameObject* enemy = GetEnemyByIndex_0200fea4(gameState, actorIndex);
                if (enemy != 0) {
                    InitEnemyNoun_020e4ce8(actorNoun, enemy, 1);
                    ((Struct_ov025_021ed634_2*)messageWindow)->pActorNoun_0_ = (int)actorNoun;
                }
            }
        }
        if (actorIndex >= 0) {
            SetMessageActorIndex_020464dc(messageWindow, (signed char)actorIndex);
            int isPartyActor = inline_ov025_021ed634(actorIndex) ? 1 : 0;
            if (isPartyActor != 0) {
                InitPartyMemberNoun_020e4bf4(actorNoun, actorIndex);
                ((Struct_ov025_021ed634_2*)messageWindow)->pActorNoun_0_ = (int)actorNoun;
            } else {
                GameObject* enemy = GetEnemyByIndex_0200fea4(gameState, actorIndex);
                if (enemy != 0) {
                    InitEnemyNoun_020e4ce8(actorNoun, enemy, 1);
                    ((Struct_ov025_021ed634_2*)messageWindow)->pActorNoun_0_ = (int)actorNoun;
                }
            }
        }

#endif
        if ((unsigned int)(messageId - 0xf1) <= 1) {
            int actionTargetIndex = messageQueue->pAction_164_->messageCombatantIndex_6_;
            if (actionTargetIndex >= 0) targetIndex = actionTargetIndex;
        }
        COPY_FIELD(messageWindow, emptyText);
        if (func_ov000_0215fb9c((int)GetBattle_ov017_021b8470(GetGameResources()->unknown_ptr_3718), messageQueue->pAction_164_->unknown_0_) != 0) {
            Struct_ov025_021ed634_8* enemy = (Struct_ov025_021ed634_8*)GetEnemyByIndex_0200fea4(gameState, targetIndex);
            if (enemy != 0) {
                enemy->pCurrentStats_138_[0x25] = enemy->nameSuffixIndex_18d_;
                BuildEnemyName_020488ec((char*)enemy);
                COPY_FIELD(messageWindow, (char*)enemy + 0x14c);
            }
#if defined(jpn)

#else
            InitEnemyNoun_020e4ce8(targetNoun, enemy, 1);
            ((Struct_ov025_021ed634_2*)messageWindow)->pTargetNoun_10_ = (int)targetNoun;
#endif
        } else {
#if defined(jpn)
            if (func_ov025_021ed5a4(targetIndex, var4)) func_02046520(messageWindow, var4);
        }

#else
            if (inline_ov025_021ed634(targetIndex)) {
                InitPartyMemberNoun_020e4bf4(targetNoun, targetIndex);
            } else {
                GameObject* enemy = GetEnemyByIndex_0200fea4(gameState, targetIndex);
                InitEnemyNoun_020e4ce8(targetNoun, enemy, 1);
            }
            if (actorIndex == targetIndex) ((Struct_ov025_021ed634_2*)messageWindow)->pTargetNoun_10_ = (int)actorNoun;
            else ((Struct_ov025_021ed634_2*)messageWindow)->pTargetNoun_10_ = (int)targetNoun;
        }

#endif
        if (messageId == 0xf2 || messageId == 0x207) {
            Struct_ov025_021ed634_8* enemy = (Struct_ov025_021ed634_8*)GetEnemyByIndex_0200fea4(gameState, targetIndex);
            if (enemy != 0 && enemy->pMonsterBattleData_148_ != 0) COPY_FIELD(messageWindow, enemy->pMonsterBattleData_148_ + 0x2c);
        }
#if defined(jpn)
        func_0204653c(messageWindow, emptyText);
#else
        func_02046558(messageWindow, emptyText);
#endif
        ActionTables_02108e10* actionTables = GetActionTables_020797dc();
        BattleAction_ov000_0215440c* action = messageQueue->pAction_164_;
        Struct_ov025_021ebb90* actionData;
        if (action->unknown_0_ == 0x1f8 || action->unknown_0_ == 0x3a9 || action->unknown_0_ == 0x3a7 || action->unknown_0_ == 0x3ac || action->unknown_0_ == 0x3ad || action->unknown_0_ == 0x392) {
            actionData = FindActionData_02079e2c((char*)actionTables, action->unknown_2_);
        } else {
            actionData = FindActionData_02079e2c((char*)actionTables, (short)action->unknown_0_);
        }
        if (actionData != 0) {
#if defined(jpn)
            func_0204653c(messageWindow, *(char**)actionData);
#else
            SetActionNoun_020e4e38(actionNoun, (Struct_020e4e38*)actionData);
            ((Struct_ov025_021ed634_2*)messageWindow)->pActionNoun_8_ = (int)actionNoun;
            ((Struct_ov025_021ed634_2*)messageWindow)->pItemOrActionNoun_18_ = (int)actionNoun;
#endif
        }
#if defined(jpn)
        func_02046504(messageWindow, emptyText);
#else
        func_02046520(messageWindow, emptyText);
#endif
#if defined(jpn)
        if (actor != 0) {
            char* var71 = GetBattleUI_ov000_02160f08(GetBattleScene_ov000_02160130());
            int var72 = actor->combatantIndex_20_;
            char* var73;
            if (inline_ov025_021ed634(var72)) {
                for (int var74 = 0; var74 < 4; var74++) {
                    if (*(int*)(var71 + 0x9a4 + var74 * 0x488) == var72) {
                        var73 = var71 + 0x958 + var74 * 0x488;
                        goto found_entry;
                    }
                }
            }
            var73 = 0;
found_entry:
            if (var73 != 0) {
                void* var75 = GetPanelSpell_ov000_02171674(var73, *(signed char*)(var73 + 0x20));
                void* var76 = GetPanelAbility_ov000_0217199c(var73, *(short*)(var73 + 0x1e));
                if (*(signed char*)messageQueue->unknown_16c_ != 0) {
                    func_02046504(messageWindow, messageQueue->unknown_16c_);
                    if (*(short*)((char*)messageQueue->pAction_164_ + 4) != 0)
                        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, messageQueue->unknown_16c_);
                } else if (var75 != 0) func_02046504(messageWindow, *(char**)var75);
                else if (var76 != 0) func_02046504(messageWindow, *(char**)var76);
            }
        }

#else
        if (actor != 0) {
            char* battleUI = GetBattleUI_ov000_02160f08(GetBattleScene_ov000_02160130());
            Struct_ov025_021ed634_6* panel = (Struct_ov025_021ed634_6*)FindPartyMemberPanel_ov025_021dafd0(battleUI, actor->combatantIndex_20_);
            if (inline_ov025_021ed634_3(actor->combatantIndex_20_)) {
                int itemId = panel->itemId_2c_;
                if (messageQueue->itemId_1ac_ != 0) itemId = (short)messageQueue->itemId_1ac_;
                if (messageId == 0x257 || messageId == 0xc) {
                    GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, actor->combatantIndex_20_);
                    if (partyMember != 0) {
                        Struct_ov025_021ed634_7* itemData = GetEquippedWeaponItemData_02054000((PartyMember_02054000*)partyMember);
                        if (itemData != 0) itemId = itemData->itemId_18_;
                    }
                }
                if (itemId > 0) {
                    InitNoun_020e46c4(&itemNoun);
                    __clear(itemSingularText, 0x80);
                    __clear(itemPluralText, 0x80);
                    itemNoun.pSingularText_0_ = itemSingularText;
                    itemNoun.pPluralText_4_ = itemPluralText;
                    func_020dcf7c(itemId, &itemNoun);
                    ((Struct_ov025_021ed634_2*)messageWindow)->pItemOrActionNoun_18_ = (int)&itemNoun;
                }
            }
        }

#endif
#if defined(jpn)
        if ((messageId == 9 && defeatedCount >= 2) || (messageId == 4 && noDamageCount >= 2) || (messageId == 7 && noDamageCount >= 2)
            || (actionData != 0 && actionData->effect_18_5_ == 1 && messageId == 0x1b && noDamageCount >= 2)) {
            strcpy(var5, var4);
            strcat(var5, data_ov025_021efbfc);
            func_02046520(messageWindow, var5);
        }

#else
        if ((messageId == 9 && defeatedCount >= 2) || (messageId == 4 && noDamageCount >= 2) || (messageId == 7 && noDamageCount >= 2)
            || ((messageId == 0xf0 || messageId == 0x209) && targetCount >= 2)
            || (actionData != 0 && actionData->effect_18_5_ == 1 && (messageId == 0x20c || messageId == 0x11f || messageId == 0x11d || messageId == 0x20b) && targetCount >= 2)
            || (actionData != 0 && actionData->effect_18_5_ == 1 && messageId == 0x1b && noDamageCount >= 2)
            || (actionData != 0 && actionData->effect_18_5_ == 1 && messageId == 0x26d && noDamageCount >= targetCount)) {
            *(messageWindow + 0x1000 + 0x9d7) = 1;
        }
        int partyCount = GetPartyOrder_020114ec((char*)gameState, partyOrder);
        unsigned char aliveCount = 0;
        unsigned char inBattleCount = 0;
        unsigned char* battleSetup = (unsigned char*)func_ov017_021b8478(GetGameResources()->unknown_ptr_3718);
        char* battleUI = GetBattleUI_ov000_02160f08(GetBattleScene_ov000_02160130());
        for (int i = 0; i < partyCount; i++) {
            Struct_ov025_021ed634_5* panel = (Struct_ov025_021ed634_5*)FindPartyMemberPanel_ov025_021dafd0(battleUI, (unsigned char)partyOrder[i]);
            if (panel != 0 && IsPartyMemberInBattle_020a35e0(battleSetup, partyOrder[i]) != 0) {
                ++inBattleCount;
                if (panel->currHP_c_ > 0) ++aliveCount;
            }
        }
        ((Struct_ov025_021ed634_4*)messageWindow)->inBattleCount_30_ = inBattleCount;
        ((Struct_ov025_021ed634_4*)messageWindow)->aliveCount_31_ = aliveCount;

#endif
        char* text = GetBattleMessageString_ov000_0216fcfc(messageQueue->pMessageStrings_168_, (short)messageId);
        if (text == 0) return;
        if (strlen(text) == 0) return;
#if defined(jpn)
        __clear(var2, 0x100);
#endif
        if (messageId == 0x205 || messageId == 0x1be || messageId == 0x1bf || messageId == 0x224 || messageId == 0x1c0 || messageId == 0x225 || messageId == 0x263
            || (unsigned int)(messageId - 0x266) <= 3) {
            __clear(formattedText, 0x100);
            void* battle = GetBattle_ov017_021b8470(GetGameResources()->unknown_ptr_3718);
            if (messageId == 0x205) {
                sprintf(formattedText, text, (double)actor->experienceMultiplier_18_);
            } else if (battle != 0) {
                sprintf(formattedText, text, (double)*(float*)((char*)battle + 0x8e3c));
            }
            if (messageId == 0x1bf || messageId == 0x224 || messageId == 0x1c0 || messageId == 0x225 || (unsigned int)(messageId - 0x264) <= 7) {
                Struct_ov025_021ed634_8* enemy = (Struct_ov025_021ed634_8*)GetEnemyByIndex_0200fea4(gameState, messageQueue->pAction_164_->messageCombatantIndex_6_);
                if (enemy != 0 && enemy->pMonsterBattleData_148_ != 0) COPY_FIELD(messageWindow, enemy->pMonsterBattleData_148_ + 0x2c);
            }
#if defined(jpn)
            func_020474a8(messageWindow, 0xc, formattedText, var2);
#else
            StartMessage_0204500c(messageWindow, formattedText, 0, 0xe3);
#endif
        } else {
#if defined(jpn)
            func_020474a8(messageWindow, 0xc, text, var2);
#else
            StartMessage_0204500c(messageWindow, text, 0, 0xe3);
#endif
        }
#if defined(jpn)
        StartMessage_0204500c(messageWindow, var2, 0);
        *(messageWindow + 0x17e1) = 0;
        *(int*)(messageWindow + 0x1730) = 0xc;
        *(int*)(messageWindow + 0x1734) = 0x12;
        SetMessageWindowRect_02042b98(messageWindow, *(int*)(messageWindow + 0x1730), 0x92, 0x100, 0x30);
        *(messageWindow + 0x17e2) = 0;
        *(unsigned char*)(messageWindow + 0x1789) |= 2;
        *(messageWindow + 0x17f6) = 1;
        *(int*)(messageWindow + 0x868) = 1;
#else
        *(messageWindow + 0x1000 + 0x9b1) = 0;
        SetMessageWindowRect_02042b98(messageWindow, 2, 0x92, 0xfc, 0x4a);
        *(messageWindow + 0x1000 + 0x9b2) = 0;
        *(unsigned char*)(messageWindow + 0x1000 + 0x95b) |= 2;
        *(messageWindow + 0x1000 + 0x9c5) = 1;
        *(int*)(messageWindow + 0x998) = 1;
#endif
        messageQueue->remainingWaitTime_160_ = messageQueue->defaultWaitTime_162_;
        if (waitTime != 0) messageQueue->remainingWaitTime_160_ = waitTime;
        messageQueue->pCurrentResult_158_ = (int)queuedResult;
        messageQueue->currentSerial_154_ = serial;
        messageQueue->isMessageShown_15e_ = 1;
    } else if (messageQueue->isMessageShown_15e_ == 1 && *(int*)(messageWindow + STATE_OFFSET) == 0) {
        unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
        unsigned int remainingWaitTime = messageQueue->remainingWaitTime_160_;
        if (deltaTime < remainingWaitTime) {
            messageQueue->remainingWaitTime_160_ = remainingWaitTime - deltaTime;
        } else {
            messageQueue->remainingWaitTime_160_ = 0;
            messageQueue->isMessageShown_15e_ = 0;
            messageQueue->pCurrentResult_158_ = 0;
            messageQueue->currentSerial_154_ = 0;
        }
    }
}
