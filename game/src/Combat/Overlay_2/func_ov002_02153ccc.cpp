#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Party_02048150;

extern "C" int *func_0202ae18(void);
extern "C" int IsInParty_02086ef0(Party_02048150 *party, int objectIndex);
extern "C" int IsLocalWirelessOn_0202b7d8(int *wireless);
extern "C" int HasPartyMemberHP_ov002_02154a34(void *actionContext, int memberIndex);
extern "C" int IsPartyMemberInBattle_ov002_02154b94(void *arg0, int memberIndex);
extern "C" void *FindActionDamageData_02079ee0(void *actionTables, int damageId);

struct Struct_ov002_02153ccc {
    unsigned char result_0_;
    unsigned char unknown_1_;
    unsigned short amount_2_;
    unsigned char isReplyPending_4_;
    unsigned char unknown_5_;
};

struct Struct_ov002_02153ccc_2 {
    short actionId_0_;
    signed char casterIndex_2_;
    unsigned char targetCount_3_;
    signed char targetIndices_4_[4];
    Struct_ov002_02153ccc effectResults_8_[4];
    Struct_ov002_02153ccc addedEffectResults_20_[4];
};

struct Struct_ov002_02153ccc_3 {
    unsigned char unknown_0_[8];
    unsigned int unknown_8_0_ : 14;
    unsigned int damageId_9_6_ : 8;
    unsigned int unknown_a_6_ : 10;
};

extern "C" void func_ov002_02153e90(Struct_ov002_02153ccc *arg0);
extern "C" int ArePartyMembersInSameZone_ov002_02154a6c(void *arg0, int targetIndex, int casterIndex);
extern "C" int RollFieldRestoreAmount_ov002_021538e4(void *actionContext, Struct_ov002_02153ccc_3 *actionData, void *damageData, int casterIndex);
extern "C" unsigned short RestorePartyMemberHP_ov002_021548c4(void *actionContext, int memberIndex, int amount, Struct_ov002_02153ccc *outResult);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);

// USA: HealFieldActionTargets_ov002_02153ccc
extern "C" ARM int HealFieldActionTargets_ov002_02153ccc(void **actionContext, Struct_ov002_02153ccc_2 *request, Struct_ov002_02153ccc_3 *actionData, int isAddedEffect) {
    if (request == 0) return 0;
    if (actionData == 0) return 0;
    Party_02048150 *party = (Party_02048150 *)GetParty_02010828(GameState::GetInstance());
    int *wireless                         = func_0202ae18();
    Struct_ov002_02153ccc *results         = request->effectResults_8_;
    int isAnyHealed                    = 0;
    if (isAddedEffect) results = request->addedEffectResults_20_;
    for (int i = 0; i < 4; i++) {
        func_ov002_02153e90(&results[i]);
    }
    for (int i = 0; i < request->targetCount_3_; i++) {
        Struct_ov002_02153ccc *effectResult = &results[i];
        int targetIndex           = request->targetIndices_4_[i];
        int amount;
        if (!IsInParty_02086ef0(party, targetIndex)) effectResult->isReplyPending_4_ = 1;
        if (!ArePartyMembersInSameZone_ov002_02154a6c(actionContext, targetIndex, request->casterIndex_2_)) {
            effectResult->result_0_ = 1;
            continue;
        }
        if (IsPartyMemberInBattle_ov002_02154b94(actionContext, targetIndex)) {
            effectResult->result_0_ = 2;
            continue;
        }
        if (!HasPartyMemberHP_ov002_02154a34(actionContext, targetIndex)) continue;
        if (request->actionId_0_ == 0x21) {
            amount = 999;
        } else {
            void *damageData = FindActionDamageData_02079ee0(*actionContext, actionData->damageId_9_6_);
            if (damageData == 0) continue;
            amount = RollFieldRestoreAmount_ov002_021538e4(actionContext, actionData, damageData, request->casterIndex_2_);
        }
        if (effectResult->isReplyPending_4_) {
            effectResult->amount_2_ = amount;
            effectResult->result_0_ = 3;
        } else {
            effectResult->amount_2_ = RestorePartyMemberHP_ov002_021548c4(actionContext, targetIndex, amount, effectResult);
        }
        if (effectResult->result_0_ == 0) continue;
        if (IsLocalWirelessOn_0202b7d8(wireless) && IsInParty_02086ef0(party, targetIndex)) {
            QueuePartyMemberStatusPacket_ov017_021c9e00(targetIndex, 0, 0, 1);
        }
        isAnyHealed = 1;
    }
    return isAnyHealed;
}
