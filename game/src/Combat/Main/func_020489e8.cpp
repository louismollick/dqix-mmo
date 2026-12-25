#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" ARM void func_02048144(void* arg0);
struct Vector3i;

struct Struct_020489e8 {
    char unknown_0_[0x41];
    unsigned char ownAlpha_41_0_ : 5;
    unsigned char unknown_41_5_ : 3;
};

struct Struct_020489e8_2 {
    unsigned short current_0_;
    unsigned short unknown_2_;
    float changePerTick_4_;
};

extern "C" void MoveCombatantAlongPath_02048f64(void* combatant);
extern "C" void UpdateCombatantSidestep_0204956c(void* combatant);

struct Struct_020489e8_3;
extern "C" void func_0204a054(struct Struct_020489e8_3* arg0);

struct Struct_020489e8_4 {
    char unknown_0_[0x10];
    int cellPosition_10_[3];
    char unknown_1c_[0x20 - 0x1c];
    int flags_20_;
};

struct Struct_020489e8_5 {
    char unknown_0_[0x44];
    int position_44_[3];
    char unknown_50_[0x54 - 0x50];
    int rotationY_54_;
    char unknown_58_[0x13c - 0x58];
    struct Struct_020489e8_4* pBattleState_13c_;
};

// USA: UpdateCombatant_020489e8
extern "C" ARM void UpdateCombatant_020489e8(struct Struct_020489e8_5* combatant) {
    func_02048144(combatant);
    if (combatant->pBattleState_13c_ == NULL) return;
    if (combatant->pBattleState_13c_->flags_20_ & 1) {
        *(Vector3i*)combatant->pBattleState_13c_->cellPosition_10_ = *(Vector3i const*)combatant->position_44_;
        combatant->pBattleState_13c_->cellPosition_10_[1] = combatant->rotationY_54_;
    }
    int isAlphaChanging = 0.0f != ((struct Struct_020489e8_2*)((char*)combatant->pBattleState_13c_ + 0x60))->changePerTick_4_;
    if (isAlphaChanging) {
        GameState* gameState = GameState::GetInstance();
        int deltaTime = gameState->GetEffectiveDeltaTime();
        int ownAlpha = ((Object3D*)((struct Struct_020489e8*)combatant))->GetOwnAlpha();
        ((AlphaTween*)(&((struct Struct_020489e8_2*)((char*)combatant->pBattleState_13c_ + 0x60))->current_0_))->SetCurrentValue((float)ownAlpha);
        float tweenedAlpha = ((AlphaTween*)((struct Struct_020489e8_2*)((char*)combatant->pBattleState_13c_ + 0x60)))->Advance(deltaTime);
        unsigned char newAlpha = (unsigned char)(int)tweenedAlpha;
        ((struct Struct_020489e8*)combatant)->ownAlpha_41_0_ = newAlpha;
    }
    MoveCombatantAlongPath_02048f64(combatant);
    UpdateCombatantSidestep_0204956c(combatant);
    func_0204a054((struct Struct_020489e8_3*)combatant);
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
