#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_02010088;
struct Random;

struct Struct_ov024_021e9f68 {
    char unknown_0_[0x14];
    unsigned int statusFlags_14_;
    char unknown_18_[0x21 - 0x18];
    unsigned char unknown_21_;
};

struct Struct_ov024_021e9f68_2 {
    char unknown_0_[0x138];
    struct Struct_ov024_021e9f68* pCurrentStats_138_;
#if defined(jpn)
    char unknown_13c_[0x144 - 0x13c];
#else
    char unknown1_13c_[0x150 - 0x13c];
#endif
    unsigned char* pPartyMemberData_150_;
};

struct Struct_ov024_021e9f68_3 {
    char unknown_0_[0xc];
    void* pTarget_c_;
    struct Random* pBattle_10_;
    char unknown_14_[0x20 - 0x14];
    short partyRedirectTargets_20_[4];
    short enemyRedirectTargets_28_[8];
    unsigned char partyCounterStates_38_[4];
    unsigned char enemyCounterStates_3c_[8];
    char unknown_44_[0x76 - 0x44];
    unsigned char isOriginalActor_76_;
    unsigned char isRedirected_77_;
};

struct Struct_ov024_021e9f68_4 {
    unsigned int unknown_0_;
    unsigned int unknown_4_;
    unsigned int unknown_8_0_ : 8;
    unsigned int targetSide_9_0_ : 2;
    unsigned int unknown_9_2_ : 22;
    unsigned int unknown_c_;
    unsigned int flags_10_;
};

struct Struct_ov024_021fe708 {
    short combatantIndices_0_[8];
};

extern const struct Struct_ov024_021fe708 gInitialOpponentCombatantIndices_ov024_021fe768;
extern const struct Struct_ov024_021fe708 gInitialRandomSideCombatantIndices_ov024_021fe708;

struct Struct_ov024_021e9f68_2* GetCombatantByID(int, int);
extern "C" int IsDead_02010088(struct Struct_02010088* object);
extern "C" int HasLeftBattle_ov024_021e6798(GameObject*);
struct GameObject;
extern "C" int func_ov024_021e7ba8(GameObject*);
extern "C" void func_ov000_0215ff50(void* arg0, short arg1, unsigned char arg2);
extern "C" int func_02085474(unsigned char* arg0);
int NextRandomMax(struct Random* random, int maximum);
extern "C" int IsCombatantIncapacitated_ov000_02155f9c(struct Random* battle, int combatantIndex, int isConfusionCounted);
extern "C" int func_ov024_021ea500(struct Struct_ov024_021e9f68_3* arg0, struct Struct_ov024_021e9f68_4* arg1, int arg2);
extern "C" int CollectEnemyCombatantIndices_ov000_0215eb1c(struct Random* battle, short* indices, int maxCount, int filterFlags);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(struct Random* battle, short* indices, int maxCount, int filterFlags);
extern "C" int func_ov000_02156558(struct Random* arg0, int arg1);

static inline int inline_ov024_021e9f68(struct Struct_ov024_021e9f68_2* arg0, int arg1) {
    return arg0->pCurrentStats_138_->unknown_21_ == arg1;
}

// USA: RedirectOrCounterAction_ov024_021e9f68
extern "C" ARM int RedirectOrCounterAction_ov024_021e9f68(struct Struct_ov024_021e9f68_3* actionRunner, short* actorIndex, short* targetIndex, struct Struct_ov024_021e9f68_4* action,
                                       unsigned char* isReflected) {
    struct Struct_ov024_021e9f68_2* target;
    GameState* gameState;
    short originalActorIndex;
    void* targetRecord;
    struct Random* random;
    unsigned char* counterState;
    short* redirectTarget;
    if (actionRunner->pTarget_c_ == 0) {
        return 0;
    }
    target = GetCombatantByID((int)actionRunner->pBattle_10_, *targetIndex);
    if (!target) {
        return 0;
    }
    if (IsDead_02010088((struct Struct_02010088*)target) || HasLeftBattle_ov024_021e6798((GameObject*)target)) {
        return 0;
    }
    gameState = GameState::GetInstance();
    random = actionRunner->pBattle_10_;
    originalActorIndex = *actorIndex;
    targetRecord = actionRunner->pTarget_c_;
    *isReflected = 0;
    if (func_ov024_021e7ba8((GameObject*)target)) {
        return 0;
    }
    if ((action->flags_10_ & 0x400) && action->targetSide_9_0_ == 1 && *actorIndex != *targetIndex) {
        if (target->pCurrentStats_138_->statusFlags_14_ & 0x200) {
            func_ov000_0215ff50(targetRecord, *actorIndex, 1);
            *actorIndex = *targetIndex;
            *targetIndex = originalActorIndex;
            actionRunner->isOriginalActor_76_ = 0;
            *isReflected = 1;
            return 0;
        }
        int isReflectorInParty = *targetIndex >= 0 && *targetIndex <= 3;
        if (isReflectorInParty) {
            struct Struct_ov024_021e9f68_2* reflectingMember = (Struct_ov024_021e9f68_2*)GetPartyMemberBaseByIndex_0200ff1c(gameState, *targetIndex);
            if (reflectingMember && func_02085474(reflectingMember->pPartyMemberData_150_) && NextRandomMax(random, 4) == 0) {
                func_ov000_0215ff50(targetRecord, *actorIndex, 1);
                *actorIndex = *targetIndex;
                *targetIndex = originalActorIndex;
                actionRunner->isOriginalActor_76_ = 0;
                *isReflected = 1;
                return 0;
            }
        }
    }
    if ((action->flags_10_ & 4) && action->targetSide_9_0_ == 1 && (target->pCurrentStats_138_->statusFlags_14_ & 0x4000000)) {
        func_ov000_0215ff50(targetRecord, *actorIndex, 2);
        *actorIndex = *targetIndex;
        *targetIndex = originalActorIndex;
        actionRunner->isOriginalActor_76_ = 0;
        return 0;
    }
    if (IsCombatantIncapacitated_ov000_02155f9c(actionRunner->pBattle_10_, *targetIndex, 0)) {
        return 0;
    }
    int isTargetInParty = 0;
    int combatantIndex = *targetIndex;
    if (combatantIndex >= 0 && combatantIndex <= 3) {
        isTargetInParty = 1;
    }
    if (isTargetInParty) {
        counterState = &actionRunner->partyCounterStates_38_[*targetIndex];
        redirectTarget = &actionRunner->partyRedirectTargets_20_[*targetIndex];
    } else {
        counterState = &actionRunner->enemyCounterStates_3c_[combatantIndex - 0xc0];
        redirectTarget = &actionRunner->enemyRedirectTargets_28_[combatantIndex - 0xc0];
    }
    int isWideAttack = func_ov024_021ea500(actionRunner, action, *actorIndex);
    if ((action->flags_10_ & 0x80) && isWideAttack == 0) {
        if (inline_ov024_021e9f68(target, 4)) {
            func_ov000_0215ff50(targetRecord, *actorIndex, 3);
            *actorIndex = *targetIndex;
            *targetIndex = originalActorIndex;
            actionRunner->isOriginalActor_76_ = 0;
            *counterState = 1;
            return 1;
        }
        if (inline_ov024_021e9f68(target, 5)) {
            struct Struct_ov024_021fe708 opponentIndices = gInitialOpponentCombatantIndices_ov024_021fe768;
            int isBackAtchaUserInParty = *targetIndex >= 0 && *targetIndex <= 3;
            int opponentCount;
            if (isBackAtchaUserInParty) {
                opponentCount = CollectEnemyCombatantIndices_ov000_0215eb1c(actionRunner->pBattle_10_, opponentIndices.combatantIndices_0_, 8, 1);
            } else {
                opponentCount = CollectPartyCombatantIndices_ov000_0215e9fc(actionRunner->pBattle_10_, opponentIndices.combatantIndices_0_, 8, 1);
            }
            if (*redirectTarget < 0) {
                *redirectTarget = opponentIndices.combatantIndices_0_[NextRandomMax(random, opponentCount)];
            }
            func_ov000_0215ff50(targetRecord, *redirectTarget, 4);
            *actorIndex = *targetIndex;
            *targetIndex = *redirectTarget;
            actionRunner->isOriginalActor_76_ = 0;
            actionRunner->isRedirected_77_ = 1;
            return 0;
        }
        if (inline_ov024_021e9f68(target, 9)) {
            int sideRoll = NextRandomMax(random, 5);
            struct Struct_ov024_021fe708 sideIndices = gInitialRandomSideCombatantIndices_ov024_021fe708;
            int isParrierInParty = *targetIndex >= 0 && *targetIndex <= 3;
            int sideCount;
            if (isParrierInParty) {
                if (sideRoll < 2) {
                    sideCount = CollectPartyCombatantIndices_ov000_0215e9fc(actionRunner->pBattle_10_, sideIndices.combatantIndices_0_, 8, 1);
                } else {
                    sideCount = CollectEnemyCombatantIndices_ov000_0215eb1c(actionRunner->pBattle_10_, sideIndices.combatantIndices_0_, 8, 1);
                }
            } else {
                if (sideRoll < 2) {
                    sideCount = CollectEnemyCombatantIndices_ov000_0215eb1c(actionRunner->pBattle_10_, sideIndices.combatantIndices_0_, 8, 1);
                } else {
                    sideCount = CollectPartyCombatantIndices_ov000_0215e9fc(actionRunner->pBattle_10_, sideIndices.combatantIndices_0_, 8, 1);
                }
            }
            if (*redirectTarget < 0) {
                *redirectTarget = sideIndices.combatantIndices_0_[NextRandomMax(random, sideCount)];
            }
            if (*targetIndex == *redirectTarget) {
                func_ov000_0215ff50(targetRecord, *redirectTarget, 10);
            } else {
                func_ov000_0215ff50(targetRecord, *redirectTarget, 5);
                *actorIndex = *targetIndex;
                actionRunner->isOriginalActor_76_ = 0;
                actionRunner->isRedirected_77_ = 1;
            }
            *targetIndex = *redirectTarget;
            return 0;
        }
        int isCountererInParty = *targetIndex >= 0 && *targetIndex <= 3;
        if (isCountererInParty) {
            struct Random* battle = actionRunner->pBattle_10_;
            if (*counterState == 0) {
                if (!func_ov000_02156558(battle, *targetIndex)) {
                    *counterState = 2;
                    return 0;
                }
                func_ov000_0215ff50(targetRecord, *actorIndex, 3);
                *actorIndex = *targetIndex;
                *targetIndex = originalActorIndex;
                *counterState = 1;
                actionRunner->isOriginalActor_76_ = 0;
                return 1;
            } else if (*counterState == 1) {
                func_ov000_0215ff50(targetRecord, *actorIndex, 3);
                *actorIndex = *targetIndex;
                *targetIndex = originalActorIndex;
                actionRunner->isOriginalActor_76_ = 0;
                return 1;
            }
        }
    }
    return 0;
}
