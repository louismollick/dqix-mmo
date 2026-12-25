#include <globaldefs.h>

extern "C" void* __clear(void* arg0, int arg1);

struct Struct_ov025_021ead5c_2 {
    char unknown_0_[0xe];
    short currHP_e_;
    char unknown_10_[0x20 - 0x10];
    struct Struct_ov025_021ead5c_2* pNext_20_;
};

struct ActionTarget_ov000_021600f8 {
    struct Struct_ov025_021ead5c_2* unknown_0_;
    char unknown_4_[0x20 - 0x4];
    struct ActionTarget_ov000_021600f8* pNext_20_;
};

struct BattleAction_ov000_0215440c {
    char unknown_0_[0x1e];
    unsigned short partyDeathMessageId_1e_;
    unsigned short enemyDeathMessageId_20_;
};

struct Struct_ov025_021ead5c {
    char unknown_0_[0x5ca];
    unsigned char isEnemyDefeatChecked_5ca_;
    unsigned char isPartyDefeatChecked_5cb_;
    char unknown_5cc_[0x5d2 - 0x5cc];
    short combatantIndices_5d2_[9];
    int combatantCount_5e4_;
    char messageQueue_5e8_[1];
};

extern "C" void* GetBattleScene_ov000_02160130(void);
extern "C" BattleAction_ov000_0215440c* GetCurrentBattleAction_ov000_02160f20(void* battleScene);
extern "C" ActionTarget_ov000_021600f8* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c* action, int index);
extern "C" int HasActionResultFlag_ov000_0215fd90(Struct_ov025_021ead5c_2* result, int flagIndex);
extern "C" short GetLatestTargetCombatantIndex_ov000_0215ffa0(ActionTarget_ov000_021600f8* entry);
extern "C" int QueueBattleMessage_ov025_021ed380(char* messageQueue, int messageId, int targetIndex, int messageKind, int result, short actorIndex, unsigned short waitTime);

static inline int inline_ov017_021c530c(int arg0) {
    return (arg0 >= 0xc0 && arg0 <= 0xc7) ? 1 : 0;
}

static inline int inline_ov025_021ead5c(int arg0) {
    return (arg0 >= 0 && arg0 <= 3) ? 1 : 0;
}

// USA: QueueDefeatMessages_ov025_021ead5c
extern "C" ARM void QueueDefeatMessages_ov025_021ead5c(Struct_ov025_021ead5c* bactResources, int isPartySide) {
    if (isPartySide == 0) {
        if (bactResources->isEnemyDefeatChecked_5ca_ != 0) {
            return;
        }
        bactResources->isEnemyDefeatChecked_5ca_ = 1;
    }
    if (isPartySide != 0) {
        if (bactResources->isPartyDefeatChecked_5cb_ != 0) {
            return;
        }
        bactResources->isPartyDefeatChecked_5cb_ = 1;
    }
    BattleAction_ov000_0215440c* action = GetCurrentBattleAction_ov000_02160f20(GetBattleScene_ov000_02160130());
    unsigned char isListed[4];
    int memberIndices[4];
    __clear(isListed, sizeof(isListed));
    int enemyIndex = 0;
    __clear(memberIndices, sizeof(memberIndices));
    int memberCount = 0;
    if (action->partyDeathMessageId_1e_ != 0 || action->enemyDeathMessageId_20_ != 0) {
        for (ActionTarget_ov000_021600f8* target = GetActionTarget_ov000_021600f8(action, 0); target != NULL; target = target->pNext_20_) {
            for (Struct_ov025_021ead5c_2* result = target->unknown_0_; result != NULL; result = result->pNext_20_) {
                if (HasActionResultFlag_ov000_0215fd90(result, 0xd) != 0) {
                    continue;
                }
                if (result->currHP_e_ > 0) {
                    continue;
                }
                int combatantIndex = GetLatestTargetCombatantIndex_ov000_0215ffa0(target);
                if (inline_ov017_021c530c(combatantIndex)) {
                    if (enemyIndex == 0) {
                        enemyIndex = combatantIndex;
                    }
                } else if (inline_ov025_021ead5c(combatantIndex)) {
                    if (isListed[combatantIndex] == 0) {
                        memberIndices[memberCount] = combatantIndex;
                        isListed[combatantIndex] = 1;
                        memberCount++;
                    }
                }
                break;
            }
        }
    }
    if (isPartySide != 0) {
        for (int i = 0; i < bactResources->combatantCount_5e4_; i++) {
            QueueBattleMessage_ov025_021ed380(bactResources->messageQueue_5e8_, 8, bactResources->combatantIndices_5d2_[i], 0, 0, -1, 0);
        }
        bactResources->combatantCount_5e4_ = 0;
    } else if (enemyIndex != 0) {
        QueueBattleMessage_ov025_021ed380(bactResources->messageQueue_5e8_, action->enemyDeathMessageId_20_, (short)enemyIndex, 0, 0, -1, 0);
    }
}
