#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov009_0218aa28 { int unknown_0_; int unknown_4_; int unknown_8_; };
struct Position_02028460_3 { int x_0_; int y_4_; int z_8_; };
struct Struct_ov001_021592bc { int unknown_0_; int unknown_4_; int unknown_8_; };
struct Struct_02059cfc_2;
struct Struct_02059cfc_3;

extern "C" void SetObject3DPositionFromVector_02059f38(struct Struct_02059cfc_2* object, struct Struct_02059cfc_3* position);
struct Vector3i;
void Vector3fixMultiplyScalar(Vector3i const*, int, Vector3i*);

struct Struct_ov025_021eeb8c {
    char unknown_0_[8];
    unsigned short combatantIndex_8_;
    unsigned short durationMs_a_;
    struct Struct_ov009_0218aa28 goalPosition_c_;
};

struct Struct_ov025_021eeb8c_2 { char unknown_0_[0x44]; struct Struct_ov009_0218aa28 position_44_; };

// USA: RunCombatantMoveMotion_ov025_021eeb8c
extern "C" ARM int RunCombatantMoveMotion_ov025_021eeb8c(struct Struct_ov025_021eeb8c* motion) {
    GameState* gameState = GameState::GetInstance();
    int deltaTime = gameState->GetEffectiveDeltaTime();
    GameObject* object = gameState->GetGameObjectByIndex(motion->combatantIndex_8_);
    if (!object) return 1;
    if (motion->durationMs_a_ <= (unsigned int)deltaTime) {
        SetObject3DPositionFromVector_02059f38((struct Struct_02059cfc_2*)object, (struct Struct_02059cfc_3*)&motion->goalPosition_c_);
        return 1;
    }
    struct Struct_ov009_0218aa28 position = ((struct Struct_ov025_021eeb8c_2*)object)->position_44_;
    int remainingDistance = Vector3fix_Distance((const Vector3fix*)((struct Position_02028460_3*)&position), (const Vector3fix*)((struct Position_02028460_3*)&motion->goalPosition_c_));
    float stepFraction = (float)(unsigned int)deltaTime / (float)motion->durationMs_a_;
    int stepDistance = (int)(((long long)remainingDistance * (int)(stepFraction * 4096.0f) + 0x800) >> 12);
    struct Struct_ov009_0218aa28 step;
    Vector3fix_Subtract((const Vector3fix*)&motion->goalPosition_c_, (const Vector3fix*)&position, (Vector3fix*)&step);
    int stepScale = fix32_Divide((fix32_t)stepDistance, (fix32_t)remainingDistance);
    Vector3fixMultiplyScalar((Vector3i const*)&step, stepScale, (Vector3i*)&step);
    Vector3fix_Add((const Vector3fix*)&position, (const Vector3fix*)&step, (Vector3fix*)&position);
    SetObject3DPositionFromVector_02059f38((struct Struct_02059cfc_2*)object, (struct Struct_02059cfc_3*)&position);
    motion->durationMs_a_ -= deltaTime;
    return 0;
}
