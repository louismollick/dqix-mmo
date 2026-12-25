#include <globaldefs.h>
#include "NitroSDK/Matrix.h"
#include "World/Object3D.h"
#include "GameState/GameState.h"

struct Random;
int NextRandomMax(Random*, int);
float NextRandomFloat01(Random*);
int fix32ReduceAngle0To2Pi(int);
void Vector3fixMultiplyScalar(const Vector3i*, int, Vector3i*);
extern "C" int func_ov000_0216f728(unsigned short*);
extern "C" void SetCameraOrbitFromArray_0202e694(void*, int*);
extern "C" {
void Vector3fix_Subtract(const Vector3i*, const Vector3i*, Vector3i*);
int Vector3fix_Length(const Vector3i*);
int fix32_Divide(int,int);
void Vector3fix_Add(const Vector3i*, const Vector3i*, Vector3i*);
void ResetBattleCamera_ov000_0216d370(void*,int,int,int);
int ComputeBattleCameraMinEyeHeight_ov000_0216f210(void*,int*);
extern int data_ov000_02183fc8;
struct Struct_ov000_02184270 { unsigned short viewChoice_0_,reachDelay_2_; int maxRollStep_4_,tallTargetCameraHeight_8_,tallTargetYawOffset_c_,maxTargetStep_10_,maxYawStep_14_; };
extern Struct_ov000_02184270 data_ov000_02184270;
struct Struct_ov000_021832c4 { Vector3i orbits_0_[4]; };
extern const Struct_ov000_021832c4 gInitialBattleCameraOrbits_ov000_021832c4;
}
struct Struct_ov000_0216e678 {
    char unknown_0_[0x10]; Vector3i target_10_; char unknown_1c_[0x21c-0x1c]; Random* pBattle_21c_;
    char unknown_220_[0x258-0x220]; int minEyeHeight_258_, shotsSinceRandomOrbit_25c_;
    unsigned char isActorTargetViewActive_260_, isTargetReached_261_, actorIndex_262_, targetIndex_263_;
    char unknown_264_[0x27c-0x264]; unsigned short* pAction_27c_;
};

// USA: StartActorTargetCamera_ov000_0216e678
extern "C" ARM void StartActorTargetCamera_ov000_0216e678(Struct_ov000_0216e678* camera, int actorIndex, int targetIndex, int isSnapSkipped, int isOrbitRandomized) {
    GameState* gameState = GameState::GetInstance();
    if (!camera->isActorTargetViewActive_260_) data_ov000_02183fc8 = 1;
    else data_ov000_02183fc8 = 0;
    if (isSnapSkipped) data_ov000_02183fc8 = 0;
    ResetBattleCamera_ov000_0216d370(camera, 0, 1, 1);
    camera->isActorTargetViewActive_260_ = 1;
    camera->isTargetReached_261_ = 0;
    camera->actorIndex_262_ = actorIndex;
    camera->targetIndex_263_ = targetIndex;
    data_ov000_02184270.maxTargetStep_10_ = 0;
    data_ov000_02184270.maxYawStep_14_ = 0;
    data_ov000_02184270.maxRollStep_4_ = 0;
    data_ov000_02184270.reachDelay_2_ = 0;
    Random* random = camera->pBattle_21c_;
    data_ov000_02184270.viewChoice_0_ = NextRandomMax(random, 100);
    if (camera->shotsSinceRandomOrbit_25c_ >= 1 && (camera->shotsSinceRandomOrbit_25c_ == 5 || NextRandomMax(random, 5 - camera->shotsSinceRandomOrbit_25c_) == 0)) isOrbitRandomized = 1;
    if (isOrbitRandomized) {
        GameObject* actor = gameState->GetGameObjectByIndex(camera->actorIndex_262_);
        GameObject* target = gameState->GetGameObjectByIndex(camera->targetIndex_263_);
        if (!actor || !target) return;
        Vector3i actorPosition(actor->obj3D_.position_), targetPosition(target->obj3D_.position_), direction, cameraTarget, centerOffset;
        int targetHeight = target->obj3D_.GetHeight();
        Vector3fix_Subtract(&targetPosition, &actorPosition, &direction);
        int separation = Vector3fix_Length(&direction);
        if (separation != 0) Vector3fixMultiplyScalar(&direction, fix32_Divide(0x1000, separation), &direction);
        if (separation / 2 > 0x3000) Vector3fixMultiplyScalar(&direction, 0x2000, &centerOffset);
        else Vector3fixMultiplyScalar(&direction, separation / 2, &centerOffset);
        Vector3fix_Add(&actorPosition, &centerOffset, &cameraTarget);
        int actorHeight = actor->obj3D_.GetHeight();
        cameraTarget.y = (int)((float)cameraTarget.y + 0.75f * (float)actorHeight);
        camera->target_10_ = cameraTarget;
        Struct_ov000_021832c4 initialOrbits(gInitialBattleCameraOrbits_ov000_021832c4);
        initialOrbits.orbits_0_[0].x = fix32ReduceAngle0To2Pi(0x2d3c);
        initialOrbits.orbits_0_[1].x = fix32ReduceAngle0To2Pi(-0x2d3c);
        initialOrbits.orbits_0_[2].x = fix32ReduceAngle0To2Pi(0x505);
        initialOrbits.orbits_0_[3].x = fix32ReduceAngle0To2Pi(-0x505);
        int isYawOffsetSkipped;
        Random* orbitRandom = camera->pBattle_21c_;
        int orbitIndex = NextRandomMax(orbitRandom, 4);
        isYawOffsetSkipped = func_ov000_0216f728(camera->pAction_27c_);
        Vector3i newOrbit(initialOrbits.orbits_0_[orbitIndex]);
        if (targetHeight > 0x2800) {
            cameraTarget.y = targetHeight / 2;
            if (cameraTarget.y < 0x2800) cameraTarget.y = 0x2800;
            newOrbit.y = (int)(4096.0f * (-1.8f + (0.6f - 0.8f * NextRandomFloat01(orbitRandom))));
            data_ov000_02184270.tallTargetCameraHeight_8_ = newOrbit.y;
            if (!isYawOffsetSkipped) data_ov000_02184270.tallTargetYawOffset_c_ = (int)(4096.0f * (1.0995574f - 0.7f * (3.1415927f * NextRandomFloat01(orbitRandom))));
            if (newOrbit.z < 0x8000) newOrbit.z = 0x8000;
        }
        SetCameraOrbitFromArray_0202e694(camera, &newOrbit.x);
        camera->shotsSinceRandomOrbit_25c_ = 0;
        data_ov000_02184270.reachDelay_2_ = 5;
        int eyeGroundDistance;
        camera->minEyeHeight_258_ = ComputeBattleCameraMinEyeHeight_ov000_0216f210(camera, &eyeGroundDistance);
    } else camera->shotsSinceRandomOrbit_25c_++;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
