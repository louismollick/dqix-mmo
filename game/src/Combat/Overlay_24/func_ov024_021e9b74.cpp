#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_02010088;
struct Random;
struct Party_02048150;

struct Struct_02000c9c_77 {
    char unknown_0_[0x21];
    unsigned char unknown_21_;
    char unknown_22_[0x2a - 0x22];
    short unknown_2a_;
};

struct Struct_ov024_021e9b74 {
    char unknown_0_[0x138];
    struct Struct_02000c9c_77* unknown_138_;
};

struct Struct_ov024_021e9b74_2 {
    char unknown_0_[0xc];
    void* pTarget_c_;
    int pBattle_10_;
    char unknown_14_[0x79 - 0x14];
    unsigned char isTargetCovered_79_;
};

struct Struct_ov024_021e9b74_3 {
    short combatantIndex_0_;
};

struct Struct_ov024_021e9b74_4 {
    char unknown_0_[0x10];
    unsigned int flags_10_;
};

struct Struct_ov024_021fe6f8 {
    short combatantIndices_0_[8];
};

struct Struct_ov024_021fe7e0 {
    int combatantIndices_0_[8];
};

extern const struct Struct_ov024_021fe6f8 gInitialAllyCombatantIndices_ov024_021fe6f8;
extern const struct Struct_ov024_021fe7e0 gInitialCandidateCombatantIndices_ov024_021fe7e0;

struct Struct_ov024_021e9b74* GetCombatantByID(int unused, int id);
extern "C" int IsDead_02010088(struct Struct_02010088* object);
extern "C" int HasLeftBattle_ov024_021e6798(GameObject* combatant);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(int battle, short* indices, int maxCount, int filterFlags);
extern "C" int CollectEnemyCombatantIndices_ov000_0215eb1c(int battle, short* indices, int maxCount, int filterFlags);
extern "C" int IsCombatantIncapacitated_ov000_02155f9c(int battle, int combatantIndex, int isConfusionCounted);
int NextRandomMax(struct Random* random, int maximum);
extern "C" void func_ov000_0215ff20(void* arg0, short arg1, unsigned char arg2);
extern "C" float GetHPRatio_ov024_021db358(struct Struct_ov024_021e9b74* combatant);
extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" int IsInParty_02086ef0(struct Party_02048150* party, int objectIndex);
extern "C" void IncrementQuestBattleCounter_ov000_0215a8d4(unsigned char* battle, int counterIndex);

static inline short inline_ov024_021e9b74(struct Struct_ov024_021e9b74* arg0) { SDK_NULL_ASSERT(arg0); return arg0->unknown_138_->unknown_2a_; }

static inline int inline_ov024_021e9b74_2(struct Struct_ov024_021e9b74* arg0, int arg1) {
    return arg0->unknown_138_->unknown_21_ == arg1;
}

// USA: RedirectToCoveringAlly_ov024_021e9b74
extern "C" ARM int RedirectToCoveringAlly_ov024_021e9b74(struct Struct_ov024_021e9b74_2* actionRunner, int actorIndex, struct Struct_ov024_021e9b74_3* targetIndex,
                                       struct Struct_ov024_021e9b74_4* action) {
    void* targetRecord;
    int candidateCount;
    int i;
    struct Random* random;
    if (actionRunner->pTarget_c_ == 0) {
        return 0;
    }
    struct Struct_ov024_021e9b74* target = GetCombatantByID(actionRunner->pBattle_10_, targetIndex->combatantIndex_0_);
    if (!target) {
        return 0;
    }
    if (IsDead_02010088((struct Struct_02010088*)target) || HasLeftBattle_ov024_021e6798((GameObject*)target)) {
        return 0;
    }
    GameState::GetInstance();
    random = (struct Random*)actionRunner->pBattle_10_;
    targetRecord = actionRunner->pTarget_c_;
    if (action->flags_10_ & 0x1000) {
        struct Struct_ov024_021fe6f8 allyIndices = gInitialAllyCombatantIndices_ov024_021fe6f8;
        int isTargetInParty = targetIndex->combatantIndex_0_ >= 0 && targetIndex->combatantIndex_0_ <= 3;
        int allyCount;
        if (isTargetInParty) {
            allyCount = CollectPartyCombatantIndices_ov000_0215e9fc(actionRunner->pBattle_10_, allyIndices.combatantIndices_0_, 8, 1);
        } else {
            allyCount = CollectEnemyCombatantIndices_ov000_0215eb1c(actionRunner->pBattle_10_, allyIndices.combatantIndices_0_, 8, 1);
        }
        struct Struct_ov024_021fe7e0 candidateIndices = gInitialCandidateCombatantIndices_ov024_021fe7e0;
        candidateCount = 0;
        for (i = 0; i < allyCount; i++) {
            struct Struct_ov024_021e9b74* forbearanceAlly = GetCombatantByID(actionRunner->pBattle_10_, allyIndices.combatantIndices_0_[i]);
            if (forbearanceAlly && targetIndex->combatantIndex_0_ != allyIndices.combatantIndices_0_[i] && !IsCombatantIncapacitated_ov000_02155f9c(actionRunner->pBattle_10_, allyIndices.combatantIndices_0_[i], 0) &&
                inline_ov024_021e9b74_2(forbearanceAlly, 8)) {
                candidateIndices.combatantIndices_0_[candidateCount++] = allyIndices.combatantIndices_0_[i];
            }
        }
        if (candidateCount > 0) {
            targetIndex->combatantIndex_0_ = candidateIndices.combatantIndices_0_[NextRandomMax(random, candidateCount)];
            func_ov000_0215ff20(targetRecord, targetIndex->combatantIndex_0_, 6);
            actionRunner->isTargetCovered_79_ = 1;
            return 1;
        }
        candidateCount = 0;
        memset(&candidateIndices, -1, sizeof(candidateIndices));
        if (GetHPRatio_ov024_021db358(target) <= 0.08f) {
            for (i = 0; i < allyCount; i++) {
                struct Struct_ov024_021e9b74* selflessnessAlly = GetCombatantByID(actionRunner->pBattle_10_, allyIndices.combatantIndices_0_[i]);
                if (selflessnessAlly && targetIndex->combatantIndex_0_ != allyIndices.combatantIndices_0_[i] && !IsCombatantIncapacitated_ov000_02155f9c(actionRunner->pBattle_10_, allyIndices.combatantIndices_0_[i], 0) &&
                    inline_ov024_021e9b74_2(selflessnessAlly, 7)) {
                    candidateIndices.combatantIndices_0_[candidateCount++] = allyIndices.combatantIndices_0_[i];
                }
            }
            if (candidateCount > 0) {
                targetIndex->combatantIndex_0_ = candidateIndices.combatantIndices_0_[NextRandomMax(random, candidateCount)];
                func_ov000_0215ff20(targetRecord, targetIndex->combatantIndex_0_, 7);
                actionRunner->isTargetCovered_79_ = 1;
                return 1;
            }
        }
        candidateCount = 0;
        memset(&candidateIndices, -1, sizeof(candidateIndices));
        for (i = 0; i < allyCount; i++) {
            struct Struct_ov024_021e9b74* whippingBoyAlly = GetCombatantByID(actionRunner->pBattle_10_, allyIndices.combatantIndices_0_[i]);
            if (whippingBoyAlly && !IsCombatantIncapacitated_ov000_02155f9c(actionRunner->pBattle_10_, allyIndices.combatantIndices_0_[i], 0) && inline_ov024_021e9b74_2(whippingBoyAlly, 6) &&
                targetIndex->combatantIndex_0_ == inline_ov024_021e9b74(whippingBoyAlly)) {
                candidateIndices.combatantIndices_0_[candidateCount++] = allyIndices.combatantIndices_0_[i];
            }
        }
        if (candidateCount > 0) {
            targetIndex->combatantIndex_0_ = candidateIndices.combatantIndices_0_[NextRandomMax(random, candidateCount)];
            func_ov000_0215ff20(targetRecord, targetIndex->combatantIndex_0_, 8);
            actionRunner->isTargetCovered_79_ = 1;
            if (IsInParty_02086ef0((struct Party_02048150*)GetParty_02010828(GameState::GetInstance()),
                                  targetIndex->combatantIndex_0_)) {
                IncrementQuestBattleCounter_ov000_0215a8d4((unsigned char*)actionRunner->pBattle_10_, 4);
            }
            return 1;
        }
        memset(&candidateIndices, -1, sizeof(candidateIndices));
    }
    return 0;
}
