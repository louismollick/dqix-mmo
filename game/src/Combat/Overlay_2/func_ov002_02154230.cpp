#include "GameState/GameState.h"
#include "Util/Random.h"
#include <globaldefs.h>
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Party_02048150;
extern "C" int IsInParty_02086ef0(Party_02048150 *party, int objectIndex);
extern "C" int IsLocalWirelessOn_0202b7d8(int *wireless);
extern "C" int IsPartyMemberInBattle_ov002_02154b94(void *arg0, int memberIndex);
extern "C" int HasPartyMemberHP_ov002_02154a34(void *actionContext, int memberIndex);
extern "C" int *func_0202ae18(void);
extern "C" void func_ov002_02153e90(char *arg0);
extern "C" int ArePartyMembersInSameZone_ov002_02154a6c(char *arg0, int targetIndex, int casterIndex);
extern "C" int func_ov002_02153be0(char *arg0, int arg1, int arg2);
extern "C" void RevivePartyMember_02048150(GameObject *gameObject, int hp, int isPartyOrderRebuildAllowed);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(GameResources *gameResources, int resumeFollowing, int updatePlayerControl, int clearFollowTrails, int recomputeCameraOffset);

struct Struct_ov002_02154230 {
    short actionId_0_;
    signed char casterIndex_2_;
    unsigned char targetCount_3_;
    signed char targetIndices_4_[4];
};

struct Struct_ov002_02154230_2 {
    unsigned char result_0_;
    unsigned char unknown_1_;
    short amount_2_;
    unsigned char isReplyPending_4_;
    unsigned char unknown_5_;
};

// USA: ReviveFieldActionTargets_ov002_02154230
extern "C" ARM int ReviveFieldActionTargets_ov002_02154230(char *actionContext, struct Struct_ov002_02154230 *request, int actionData, int isAddedEffect) {
    if (request == NULL) return 0;
    if (actionData == 0) return 0;
    GameState *gameState                  = GameState::GetInstance();
    GameResources *gameResources             = GetGameResources();
    Party_02048150 *party = (Party_02048150 *) GetParty_02010828(gameState);
    int *wireless                       = func_0202ae18();
    struct Struct_ov002_02154230_2 *results       = (struct Struct_ov002_02154230_2 *) ((char *) request + 8);
    unsigned char isAnyRevived              = 0;
    if (isAddedEffect) results = (struct Struct_ov002_02154230_2 *) ((char *) request + 0x20);
    for (int i = 0; i < 4; i++) {
        func_ov002_02153e90((char *) &results[i]);
    }
    for (int i = 0; i < request->targetCount_3_; i++) {
        struct Struct_ov002_02154230_2 *effectResult = &results[i];
        int targetIndex                  = request->targetIndices_4_[i];
        if (!IsInParty_02086ef0(party, targetIndex)) effectResult->isReplyPending_4_ = 1;
        if (!ArePartyMembersInSameZone_ov002_02154a6c(actionContext, targetIndex, request->casterIndex_2_)) {
            effectResult->result_0_ = 1;
            continue;
        }
        if (IsPartyMemberInBattle_ov002_02154b94(actionContext, targetIndex)) {
            effectResult->result_0_ = 2;
            continue;
        }
        if (HasPartyMemberHP_ov002_02154a34(actionContext, targetIndex)) continue;
        int restoredHP       = 0;
        unsigned char isRevived = 0;
        GameObject *target    = GetPartyMemberBaseByIndex_0200ff1c(gameState, targetIndex);
        if (target == NULL) continue;
        if (request->actionId_0_ == 0x27) {
            isRevived     = 1;
            restoredHP = target->baseStats_->primaryStats.maxHP / 2;
            if (target->baseStats_->primaryStats.maxHP % 2) restoredHP++;
        } else if (request->actionId_0_ == 0x26) {
            isRevived       = 0;
            int successChance = func_ov002_02153be0(actionContext, actionData, request->casterIndex_2_);
            if (NextRandomMax(GetBTRandom(), 100) < successChance) {
                isRevived     = 1;
                int scaledHP  = target->baseStats_->primaryStats.maxHP * (successChance - 25);
                restoredHP = scaledHP / 100;
                if (scaledHP % 100) restoredHP++;
            }
        } else if (request->actionId_0_ == 0x197) {
            isRevived     = 1;
            restoredHP = 999;
        }
        if (!isRevived) continue;
        effectResult->result_0_ = 3;
        if (effectResult->isReplyPending_4_) {
            effectResult->amount_2_ = restoredHP;
            effectResult->result_0_  = 3;
        } else {
            RevivePartyMember_02048150(target, restoredHP, 1);
        }
        if (IsLocalWirelessOn_0202b7d8(wireless) && IsInParty_02086ef0(party, targetIndex)) {
            QueuePartyMemberStatusPacket_ov017_021c9e00(targetIndex, 1, 0, 1);
        }
        if (IsInParty_02086ef0(party, targetIndex)) {
            RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
        }
        isAnyRevived = 1;
    }
    return isAnyRevived;
}
