#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"

struct Struct_02033834;
extern "C" void SetFacingInstantly_02033874(struct Struct_02033834* object, int angle);

struct Struct_ov025_021eeca4 {
    char unknown_0_[8];
    unsigned short combatantIndex_8_;
    unsigned short durationMs_a_;
    short goalAngle_c_;
};

// USA: RunCombatantTurnMotion_ov025_021eeca4
extern "C" ARM int RunCombatantTurnMotion_ov025_021eeca4(struct Struct_ov025_021eeca4* motion) {
    GameState* gameState = GameState::GetInstance();
    unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
    GameObject* combatant = gameState->GetCombatantByIndex(motion->combatantIndex_8_);
    if (motion->durationMs_a_ <= deltaTime) {
        SetFacingInstantly_02033874((struct Struct_02033834*)combatant, motion->goalAngle_c_);
        return 1;
    }
    fix32_t facing = combatant->obj3D_.rotation_.y;
    float remainingAngle = fix32SignedAngleDistance(facing, motion->goalAngle_c_);
    float stepFraction = (float)deltaTime / (float)motion->durationMs_a_;
    SetFacingInstantly_02033874((struct Struct_02033834*)combatant, fix32ReduceAngle0To2Pi(facing + (int)(remainingAngle * stepFraction)));
    motion->durationMs_a_ -= deltaTime;
    return 0;
}
