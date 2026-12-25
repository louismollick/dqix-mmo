#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Util/Random.h"

struct Struct_ov024_021e67c8_3 {
    char unknown_0_[0x21];
    unsigned char stance_21_;
    char unknown_22_[0x40 - 0x22];
    unsigned char wooshSusceptibility_40_;
};

struct Struct_ov024_021e67c8 {
    char unknown_0_[0x138];
    struct Struct_ov024_021e67c8_3* pCurrentStats_138_;
};

struct Struct_ov024_021e67c8_2 {
    char unknown_0_[0x10];
    void* pBattle_10_;
};

extern "C" signed char func_ov000_02159e60(void* arg0, int arg1);
struct Struct_ov024_021e67c8* GetCombatantByID(int, int);
extern "C" float GetStanceDamageMultiplier_02074938(int stance);
struct GameObject;
extern "C" int HasPincushion_ov024_021e67b0(GameObject*);
struct Party_02048150;
extern "C" int IsInParty_02086ef0(Party_02048150*, int);
extern "C" void IncrementQuestBattleCounter_ov000_0215a8d4(unsigned char*, int);
extern "C" int HasEnemyTrait_ov000_02156068(void* battle, int combatantIndex, int kind, int traitType);
struct Struct_ov024_021dd028_5;
extern "C" int HasSuperHighTension_ov024_021dd260(Struct_ov024_021dd028_5*);

// USA: CalculateFollowUpHitDamage_ov024_021e67c8
extern "C" ARM int CalculateFollowUpHitDamage_ov024_021e67c8(struct Struct_ov024_021e67c8_2* actionRunner, int actorIndex, int targetIndex) {
    void* battle = actionRunner->pBattle_10_;
    int level = func_ov000_02159e60(battle, actorIndex);
    float damage = (level + 5) * NextRandomFloatBetween((struct Random*)battle, 0.8f, 1.0f);
    if (damage > 100.0f) {
        damage = 100.0f;
    }
    struct Struct_ov024_021e67c8* target = GetCombatantByID((int)actionRunner->pBattle_10_, targetIndex);
    if (target) {
        damage = damage * (target->pCurrentStats_138_->wooshSusceptibility_40_ / 100.0f);
    }
    if (target) {
        if (target->pCurrentStats_138_->stance_21_ <= 3) {
            damage = damage * GetStanceDamageMultiplier_02074938((signed char)target->pCurrentStats_138_->stance_21_);
        }
        if (HasPincushion_ov024_021e67b0((GameObject*)target)) {
            damage = damage * GetStanceDamageMultiplier_02074938(1);
        }
        if (IsInParty_02086ef0((Party_02048150*)(GetParty_02010828(GameState::GetInstance())), targetIndex) &&
            target && target->pCurrentStats_138_->stance_21_ == 1) {
            IncrementQuestBattleCounter_ov000_0215a8d4((unsigned char*)actionRunner->pBattle_10_, 0);
        }
    }
    if (HasEnemyTrait_ov000_02156068(actionRunner->pBattle_10_, targetIndex, 0, 1)) {
        damage = NextRandomMax((struct Random*)actionRunner->pBattle_10_, 2);
    }
    if (HasSuperHighTension_ov024_021dd260((Struct_ov024_021dd028_5*)target)) {
        damage = 0.5f * damage;
    }
    return damage;
}
