#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"
#include "Util/Random.h"

extern "C" void ResetBattleCamera_ov000_0216d370(void* camera, int resetRoll, int resetFieldOfView, int resetTurns);
extern "C" void func_ov000_0216d234(void* arg0, void* arg1, void* arg2);

struct Struct_0202ecc8 { unsigned int unknown_0_[12]; };
struct Struct_0202ecc8_2;
extern "C" void SetCameraTransform_0202ecc8(struct Struct_0202ecc8_2* camera, struct Struct_0202ecc8* transform);
extern "C" void EnableCameraTransform_0202ecec(unsigned char* camera);
extern "C" void SetCameraOrbitFromArray_0202e694(void* camera, int* orbit);

extern Vector3i gBattleCameraTargetOffset_ov000_02183274;

struct Struct_ov000_0216da34 {
    char unknown_0_[0x10];
    Vector3i target_10_;
    char unknown_1c_[0x21c - 0x1c];
    struct Random* pBattle_21c_;
    char unknown_220_[0x23c - 0x220];
    int distancePerUpdate_23c_;
};

// USA: AimBattleCameraBetweenCombatants_ov000_0216da34
extern "C" ARM void AimBattleCameraBetweenCombatants_ov000_0216da34(struct Struct_ov000_0216da34* camera, int actorIndex, int targetIndex) {
    GameState* gameState = GameState::GetInstance();
    GameObject* actor = gameState->GetCombatantByIndex(actorIndex);
    GameObject* target = gameState->GetCombatantByIndex(targetIndex);
    if (actor == NULL || target == NULL) {
        return;
    }
    ResetBattleCamera_ov000_0216d370(camera, 1, 1, 1);
    Vector3fix actorPosition = actor->obj3D_.position_;
    Vector3fix targetPosition = target->obj3D_.position_;
    Vector3fix direction;
    Vector3fix midpoint;
    if (actorIndex != targetIndex) {
        Vector3fix_Subtract(&targetPosition, &actorPosition, &direction);
        Vector3fix_Normalize(&direction, &direction);
        Vector3fix_Add(&targetPosition, &actorPosition, &midpoint);
        Vector3fixMultiplyScalar(&midpoint, 0x800, &midpoint);
    } else {
        fix32_t actorYaw = actor->obj3D_.rotation_.y;
        fix32_t yawCosine = fix32cos(actorYaw);
        direction.x = fix32sin(actorYaw);
        direction.y = 0;
        direction.z = yawCosine;
        midpoint = actorPosition;
    }
    struct Struct_0202ecc8 transform;
    func_ov000_0216d234(&direction, &midpoint, &transform);
    SetCameraTransform_0202ecc8((struct Struct_0202ecc8_2*)camera, &transform);
    EnableCameraTransform_0202ecec((unsigned char*)camera);
    Vector3i cameraTarget = gBattleCameraTargetOffset_ov000_02183274;
    int baseYaw;
    struct Random* random = camera->pBattle_21c_;
    baseYaw = 0;
    if (NextRandomMax(random, 2) == 0) {
        baseYaw = 0x3244;
    }
    int yaw;
    if (NextRandomMax(random, 2) == 0) {
        yaw = fix32ReduceAngle0To2Pi(baseYaw + 0x4cc);
    } else {
        yaw = fix32ReduceAngle0To2Pi(baseYaw - 0x4cc);
    }
    int orbit[3];
    orbit[0] = yaw;
    orbit[1] = 0x1000;
    orbit[2] = 0x8000;
    camera->target_10_ = cameraTarget;
    SetCameraOrbitFromArray_0202e694(camera, orbit);
    camera->distancePerUpdate_23c_ = -20;
}
