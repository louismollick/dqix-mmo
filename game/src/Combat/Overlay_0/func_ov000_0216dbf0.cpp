#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void ResetBattleCamera_ov000_0216d370(char* camera, int resetRoll, int resetFieldOfView, int resetTurns);
extern "C" void SetBattleCameraAnchor_ov000_0216d530(void*, int);
extern "C" void SetCameraOrbitFromArray_0202e694(void* camera, int* orbit);

extern Vector3i gInitialBattleCameraTarget_ov000_02183280;

// USA: AimBattleCameraAtObjects_ov000_0216dbf0
extern "C" ARM void AimBattleCameraAtObjects_ov000_0216dbf0(char* camera, int* objectIndices, int objectCount, short isHighView) {
    ResetBattleCamera_ov000_0216d370(camera, 1, 1, 1);
    *(unsigned char*)(camera + 0x220) = 3;

    Vector3i cameraTarget = gInitialBattleCameraTarget_ov000_02183280;
    Vector3i orbit;
    orbit.x = 0x5e38;

    GameState* gameState = GameState::GetInstance();

    int farthestDistance = 0;
    int halfRadius = 0;
    int tallestHeight = 0x2000;

    if (objectCount == 1) {
        GameObject* object = gameState->GetGameObjectByIndex(*objectIndices);
        if (object != 0) {
            SetBattleCameraAnchor_ov000_0216d530(camera, *objectIndices);
            halfRadius = object->obj3D_.GetRadius() >> 1;
            tallestHeight = object->obj3D_.GetHeight();
        }
    } else {
        for (int i = 0; i < objectCount; i++, objectIndices++) {
            GameObject* object = gameState->GetGameObjectByIndex(*objectIndices);
            if (object != 0) {
                Vector3i position = object->obj3D_.position_;
                int objectDistance = Vector3fix_Length(&position);
                if (farthestDistance < objectDistance) {
                    farthestDistance = objectDistance;
                    halfRadius = object->obj3D_.GetRadius() >> 1;
                }
                if (tallestHeight < object->obj3D_.GetHeight()) {
                    tallestHeight = object->obj3D_.GetHeight();
                }
            }
        }
    }

    cameraTarget.y = tallestHeight >> 1;
    orbit.y = 0x1000;
    int widthFitDistance = (int)((((unsigned long long)((long long)(farthestDistance + halfRadius) * 0x3000)) + 0x800ULL) >> 12);
    int heightFitDistance = (int)((((unsigned long long)((long long)tallestHeight * 0x3000)) + 0x800ULL) >> 12);

    if (heightFitDistance < widthFitDistance) {
        orbit.z = widthFitDistance;
    } else {
        orbit.z = heightFitDistance;
    }

    if (!(isHighView != 0)) {
        orbit.y = 0x1000;
        if (orbit.z < 0x7000) {
            orbit.z = 0x7000;
        } else if (orbit.z > 0x10000) {
            orbit.y = orbit.y + (orbit.z - 0x10000) / 2;
        }
    } else {
        cameraTarget.y = 0xb85;
        orbit.y = 0x3999;
        if (orbit.z < 0xe000) {
            orbit.z = 0xe000;
        }
    }

    *(Vector3i*)(camera + 0x10) = cameraTarget;
    SetCameraOrbitFromArray_0202e694(camera, (int*)&orbit);
    *(int*)(camera + 0x238) = 0x1c;
    *(int*)(camera + 0x23c) = 0x14;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
