#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"
#include "Util/Random.h"

struct ActionResult_ov000_021584e8;
struct BattleAction_ov000_0215440c { char unknown_0_[9]; unsigned char targetCount_9_; };
struct Struct_ov024_021e62cc {
    char unknown_0_[0x14];
    unsigned char redirectKinds_14_[3];
    unsigned char indexCount_17_;
    unsigned char actionResultCount_18_;
};
struct Struct_ov024_021e62cc_2 { char unknown_0_[0xc]; short amount_c_; };
struct Struct_ov024_021e62cc_3 {
    char unknown_0_[4];
    short objectIndex_4_;
};
struct Struct_ov024_021e62cc_4 {
#if defined(jpn)
    char unknown_0_[0x144];
#else
    char unknown1_0_[0x150];
#endif
    unsigned char* pPartyMemberData_150_;
};
struct Struct_ov024_021e62cc_5 { char unknown_0_[0x10]; int flags_10_; };
struct Struct_ov024_021e62cc_6 {
    char unknown_0_[4];
    struct BattleAction_ov000_0215440c* pCurrentAction_4_;
    void* pActor_8_;
    char unknown_c_[4];
    void* pBattle_10_;
};
struct Struct_ov024_021e62cc_7 { int combatantIndex_0_; int damage_4_; };

extern "C" int IsDead_02010088(struct Struct_02010088* object);
extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char*);
extern "C" int GetLatestTargetCombatantIndex_ov000_0215ffa0(struct Struct_ov024_021e62cc* entry);
extern "C" struct Struct_ov024_021e62cc* GetActionTarget_ov000_021600f8(struct BattleAction_ov000_0215440c* action, int index);
extern "C" struct Struct_ov024_021e62cc_2* GetTargetResult_ov000_0215fff4(void* target, int index, int listIndex);
extern "C" int HasLeftBattle_ov024_021e6798(GameObject* combatant);
extern "C" int HasPincushion_ov024_021e67b0(GameObject* combatant);
extern "C" int func_02085400(unsigned char* arg0);
extern "C" int HasEnemyTrait_ov000_02156068(void* battle, int combatantIndex, int kind, int traitType);
extern "C" short ApplyDamage_ov000_0215a004(void* battle, int attackerIndex, int targetIndex, int damage, unsigned long long* resultFlags, struct Struct_ov024_021e62cc_5* action, int isCriticalHit, int defeatFlags);
extern "C" struct ActionResult_ov000_021584e8* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" int IsActionResultFlagSet_ov000_02159f18(void* battle, unsigned long long flags, int flagIndex);
extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int combatantIndex, int partyMessageId, int enemyMessageId);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void SetActionResult_ov000_0215ccbc(int battle, struct ActionResult_ov000_021584e8* result, GameObject* combatant,
                            short amount, short currHP, short currMP, unsigned long long flags, unsigned char isCriticalHit);
extern "C" void AppendActorResult_ov000_0215fe84(void* actor, void* result, int listIndex);

static inline short inline_ov024_021e57e0(ModifiableCombatStats* arg0) {
    return arg0->primaryStats.currMP;
}

// USA: ReturnDamageToActor_ov024_021e62cc
extern "C" ARM void ReturnDamageToActor_ov024_021e62cc(struct Struct_ov024_021e62cc_6* actionRunner, int actorIndex, struct Struct_ov024_021e62cc_5* action) {
    GameState* gameState = GameState::GetInstance();
    if (GetUnwinnableBattleKind_ov000_0215fc60((char*)actionRunner->pBattle_10_) != 0) return;
    if (!(action->flags_10_ & 0x80)) return;
    GameObject* actor = GetCombatantByID((int)actionRunner->pBattle_10_, actorIndex);
    if (!actor) return;
    if (IsDead_02010088((struct Struct_02010088*)actor)) return;

    int damagedTargetCount = 0;
    struct Struct_ov024_021e62cc_7 targetDamages[8];
    memset(targetDamages, damagedTargetCount, sizeof(targetDamages));
    for (int i = 0; i < actionRunner->pCurrentAction_4_->targetCount_9_; i++) {
        struct Struct_ov024_021e62cc* target = GetActionTarget_ov000_021600f8(actionRunner->pCurrentAction_4_, i);
        if (!target) continue;
        int isCounterattack = 0;
        for (int j = 1; j < target->indexCount_17_; j++) {
            if (target->redirectKinds_14_[j] == 3) isCounterattack = 1;
        }
        if (isCounterattack) continue;
        int targetIndex = GetLatestTargetCombatantIndex_ov000_0215ffa0(target);
        if (actorIndex == targetIndex) continue;
        int isTargetListed = 0;
        for (int j = 0; j < damagedTargetCount; j++) {
            if (targetIndex == targetDamages[j].combatantIndex_0_) {
                isTargetListed = 1;
                for (int k = 0; k < target->actionResultCount_18_; k++) {
                    struct Struct_ov024_021e62cc_2* listedResult = GetTargetResult_ov000_0215fff4(target, k, 0);
                    if (listedResult) targetDamages[j].damage_4_ += listedResult->amount_c_;
                }
            }
        }
        if (isTargetListed) continue;
        targetDamages[damagedTargetCount].combatantIndex_0_ = targetIndex;
        for (int j = 0; j < target->actionResultCount_18_; j++) {
            struct Struct_ov024_021e62cc_2* targetResult = GetTargetResult_ov000_0215fff4(target, j, 0);
            if (targetResult) targetDamages[damagedTargetCount].damage_4_ += targetResult->amount_c_;
        }
        damagedTargetCount++;
    }

    for (int i = 0; i < damagedTargetCount; i++) {
        GameObject* combatant = GetCombatantByID((int)actionRunner->pBattle_10_, (short)targetDamages[i].combatantIndex_0_);
        if (!combatant) continue;
        if (IsDead_02010088((struct Struct_02010088*)combatant)) continue;
        if (HasLeftBattle_ov024_021e6798(combatant)) continue;
        if (targetDamages[i].damage_4_ <= 0) continue;
        float damageRatio = 0.25f;
        int isPartyMember = 0;
        if (targetDamages[i].combatantIndex_0_ >= 0 && targetDamages[i].combatantIndex_0_ <= 3) isPartyMember = 1;
        if (isPartyMember) {
            GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, targetDamages[i].combatantIndex_0_);
            if (!partyMember) continue;
            struct Random* random = (struct Random*)actionRunner->pBattle_10_;
            int isDamageReturned = 0;
            if (HasPincushion_ov024_021e67b0(partyMember)) {
                damageRatio = 0.25f;
                isDamageReturned = 1;
            } else if (func_02085400(((struct Struct_ov024_021e62cc_4*)partyMember)->pPartyMemberData_150_)) {
                if (NextRandomMax(random, 100) < 50) {
                    damageRatio = 0.2f;
                    isDamageReturned = 1;
                }
            }
            if (!isDamageReturned) continue;
        } else {
            if (!HasPincushion_ov024_021e67b0(combatant)) continue;
        }
        int returnedDamage = damageRatio * targetDamages[i].damage_4_;
        if (HasEnemyTrait_ov000_02156068(actionRunner->pBattle_10_, actorIndex, 0, 1)) {
            returnedDamage = NextRandomMax((struct Random*)actionRunner->pBattle_10_, 2);
        }
        if (returnedDamage <= 0) continue;
        unsigned long long resultFlags = 0;
        short currHP = ApplyDamage_ov000_0215a004(actionRunner->pBattle_10_, ((struct Struct_ov024_021e62cc_3*)combatant)->objectIndex_4_, actorIndex, returnedDamage, &resultFlags, action, 0, 0);
        struct ActionResult_ov000_021584e8* actionResult = GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
        if (!actionResult) return;
        AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, actionResult, SelectPartyOrEnemyMessage_ov024_021da644(actorIndex, 0x1b4, 0x22b));
        SetActionResult_ov000_0215ccbc((int)actionRunner->pBattle_10_, actionResult, actor, returnedDamage, currHP, inline_ov024_021e57e0(actor->currentStats_), resultFlags, 0);
        AppendActorResult_ov000_0215fe84(actionRunner->pActor_8_, actionResult, 4);
        ((unsigned char*)actionRunner->pBattle_10_)[0x8e02]++;
        if (IsActionResultFlagSet_ov000_02159f18(actionRunner->pBattle_10_, resultFlags, 2)) {
            actionResult = GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
            if (!actionResult) return;
            AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, actionResult, SelectPartyOrEnemyMessage_ov024_021da644(actorIndex, 0x1b3, 0x22a));
            SetActionResult_ov000_0215ccbc((int)actionRunner->pBattle_10_, actionResult, actor, 0, currHP, inline_ov024_021e57e0(actor->currentStats_), 0, 0);
            AppendActorResult_ov000_0215fe84(actionRunner->pActor_8_, actionResult, 4);
            ((unsigned char*)actionRunner->pBattle_10_)[0x8e02]++;
        }
        if (IsActionResultFlagSet_ov000_02159f18(actionRunner->pBattle_10_, resultFlags, 2)) return;
    }
}
