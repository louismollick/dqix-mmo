#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"
#include "Util/Random.h"

extern "C" void __clear(void* arg0, int arg1);
extern "C" void ResetBattleCamera_ov000_0216d370(void* camera, int resetRoll, int resetFieldOfView, int resetTurns);
extern "C" void Vector3fix_Add(const Vector3fix* arg0, const Vector3fix* arg1, Vector3fix* arg2);

struct Struct_ov000_0216e250 {
    int unknown_0_, unknown_4_, unknown_8_;
};
struct Combatant_02049b54_2;
extern "C" struct Struct_ov000_0216e250 GetCombatantLineupPosition_02049b54(struct Combatant_02049b54_2* combatant);
extern "C" void SetCameraOrbitFromArray_0202e694(void* camera, int* orbit);

extern int gBattleCameraYawSpeedTable_ov000_0218323c[];
extern int data_ov000_02183244[];
extern int data_ov000_0218324c[];
extern int data_ov000_02183254[];

struct Struct_ov000_0216e250_2 {
    char unknown_0_[0x10];
    Vector3i target_10_;
    char unknown_1c_[0x21c - 0x1c];
    struct Random* pBattle_21c_;
    char unknown_220_[0x238 - 0x220];
    int yawSpeed_238_;
};

// USA: AimBattleCameraAtTargets_ov000_0216e250
extern "C" ARM void AimBattleCameraAtTargets_ov000_0216e250(struct Struct_ov000_0216e250_2* camera, int* targetIndices, int targetCount) {
    if (targetCount <= 0) return;

    ResetBattleCamera_ov000_0216d370(camera, 1, 1, 1);
    GameState* gameState = GameState::GetInstance();
    Vector3i cameraTarget;
    __clear(&cameraTarget, sizeof(cameraTarget));
    for (int i = 0; i < targetCount; i++) {
        GameObject* target = gameState->GetCombatantByIndex(targetIndices[i]);
        if (target != NULL) {
            struct Struct_ov000_0216e250 position = GetCombatantLineupPosition_02049b54((struct Combatant_02049b54_2*)target);
            Vector3fix_Add(&cameraTarget, (Vector3fix*)&position, &cameraTarget);
        }
    }
    Vector3fixMultiplyScalar(&cameraTarget, (int)(4096.0f * (1.0f / (float)targetCount)), &cameraTarget);
    cameraTarget.y += 0x18cc;

    int isEnemy = 0;
    if (gameState->GetCombatantByIndex(targetIndices[0])->obj3D_.unknown_0_ & 0x400) isEnemy = 1;
    int yaw;
    int yawSpeed;
    if (isEnemy == 0) {
        int randomSlot = NextRandomMax(camera->pBattle_21c_, 2);
        yaw = data_ov000_02183244[randomSlot];
        yawSpeed = data_ov000_0218324c[randomSlot];
    } else {
        int randomSlot = NextRandomMax(camera->pBattle_21c_, 2);
        yaw = data_ov000_02183254[randomSlot];
        yawSpeed = gBattleCameraYawSpeedTable_ov000_0218323c[randomSlot];
    }
    int orbit[3];
    orbit[0] = yaw;
    orbit[1] = 0;
    orbit[2] = 0x9000;
    camera->target_10_ = cameraTarget;
    SetCameraOrbitFromArray_0202e694(camera, orbit);
    camera->yawSpeed_238_ = yawSpeed;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
