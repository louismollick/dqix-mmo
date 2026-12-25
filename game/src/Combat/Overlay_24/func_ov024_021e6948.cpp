#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov024_021e6948_3 {
    char unknown_0_[0x21];
    unsigned char stance_21_;
};

struct Struct_ov024_021e6948 {
    char unknown_0_[0x138];
    struct Struct_ov024_021e6948_3* pCurrentStats_138_;
};

struct Struct_02000c9c_76;

struct Struct_ov024_021e6948_2 {
    char unknown_0_[0x10];
    struct Struct_02000c9c_76* pBattle_10_;
};

struct Struct_ov024_021e6948* GetCombatantByID(int, int);
extern "C" float GetStanceDamageMultiplier_02074938(int stance);
struct GameObject;
extern "C" int HasPincushion_ov024_021e67b0(GameObject*);
struct GameState;
extern "C" void* GetParty_02010828(GameState*);
struct Party_02048150;
extern "C" int IsInParty_02086ef0(Party_02048150*, int);
extern "C" void IncrementQuestBattleCounter_ov000_0215a8d4(unsigned char*, int);
extern "C" int HasEnemyTrait_ov000_02156068(struct Struct_02000c9c_76* battle, int combatantIndex, int kind, int traitType);
struct Random;
int NextRandomMax(Random*, int);
struct Struct_ov024_021dd028_5;
extern "C" int HasSuperHighTension_ov024_021dd260(Struct_ov024_021dd028_5*);

// USA: CalculateFinalHitDamage_ov024_021e6948
extern "C" ARM int CalculateFinalHitDamage_ov024_021e6948(struct Struct_ov024_021e6948_2* actionRunner, int targetIndex, int firstHitDamage, int earlierHitCount) {
    float damage = (float)firstHitDamage * (float)earlierHitCount / 8.0f;
    struct Struct_ov024_021e6948* target = GetCombatantByID((int)actionRunner->pBattle_10_, targetIndex);
    if (target) {
        if (target->pCurrentStats_138_->stance_21_ <= 3) {
            damage = damage * GetStanceDamageMultiplier_02074938((signed char)target->pCurrentStats_138_->stance_21_);
        }
        if (HasPincushion_ov024_021e67b0((GameObject*)target)) {
            damage = damage * GetStanceDamageMultiplier_02074938(1);
        }
        if (IsInParty_02086ef0((Party_02048150*)(GetParty_02010828((GameState*)GameState::GetInstance())), targetIndex) &&
            target && target->pCurrentStats_138_->stance_21_ == 1) {
            IncrementQuestBattleCounter_ov000_0215a8d4((unsigned char*)actionRunner->pBattle_10_, 0);
        }
    }
    if (damage > 0 && HasEnemyTrait_ov000_02156068(actionRunner->pBattle_10_, targetIndex, 0, 1)) {
        damage = NextRandomMax((Random*)actionRunner->pBattle_10_, 2);
    }
    if (HasSuperHighTension_ov024_021dd260((Struct_ov024_021dd028_5*)target)) {
        damage = 0.5f * damage;
    }
    return damage;
}
