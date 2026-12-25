#include <globaldefs.h>
#include <GameState/GameState.h>
#include <Graphics/Vector.h>

extern "C" int func_ov000_0216f728(unsigned short*);
extern "C" void SetCameraOrbitFromArray_0202e694(void*, int*);
extern "C" int GetCameraRoll_0202e88c(void*);
extern "C" void SetCameraRoll_0202e874(unsigned char*, int);
extern "C" {
void SetCameraOrbit_0202e5d8(void*,int,int,int);
extern int data_ov000_02183fc8;
struct Struct_ov000_02184270_2 { unsigned short viewChoice_0_,reachDelay_2_; int maxRollStep_4_,tallTargetCameraHeight_8_,tallTargetYawOffset_c_,maxTargetStep_10_,maxYawStep_14_; };
extern Struct_ov000_02184270_2 data_ov000_02184270;
extern const int gBattleCameraDistanceTable_ov000_02183268[];
extern const int gBattleCameraHeightTable_ov000_02183298[];
extern const short gBattleCameraRollTable_ov000_0218325c[];
}
struct Struct_ov000_0216ea38 {
    char unknown_0_[0x10]; Vector3i target_10_; char unknown_1c_[0x70-0x1c]; Vector3i orbit_70_;
    char unknown_7c_[0x260-0x7c]; unsigned char isActorTargetViewActive_260_,isTargetReached_261_,actorIndex_262_,targetIndex_263_;
    char unknown_264_[0x27c-0x264]; unsigned short* pAction_27c_;
};

// USA: UpdateActorTargetCamera_ov000_0216ea38
extern "C" ARM void UpdateActorTargetCamera_ov000_0216ea38(Struct_ov000_0216ea38* camera) {
    if (!camera->isActorTargetViewActive_260_) return;
    GameState* gameState = GameState::GetInstance();
    data_ov000_02184270.maxTargetStep_10_ += 0xcc;
    data_ov000_02184270.maxYawStep_14_ += 0x14;
    data_ov000_02184270.maxRollStep_4_ += 4;
    GameObject* actor = gameState->GetGameObjectByIndex(camera->actorIndex_262_);
    GameObject* target = gameState->GetGameObjectByIndex(camera->targetIndex_263_);
    if (!actor || !target) return;
    int actorHeight = actor->obj3D_.GetHeight(), targetHeight = target->obj3D_.GetHeight();
    int isCenteredOnTarget = 0;
    if (actorHeight >= 0x2000) isCenteredOnTarget = 1;
    if (targetHeight >= 0x2000) isCenteredOnTarget = 0;
    if (targetHeight < 0x2000 && actorHeight < 0x2000) isCenteredOnTarget = data_ov000_02184270.viewChoice_0_ % 2;
    Vector3i actorPosition(actor->obj3D_.position_), targetPosition(target->obj3D_.position_), direction, wantedCameraTarget, centerOffset;
    Vector3fix_Subtract(&targetPosition, &actorPosition, &direction);
    int separation = Vector3fix_Length(&direction);
    if (separation) Vector3fixMultiplyScalar(&direction, fix32_Divide(0x1000,separation), &direction);
    if (separation / 2 > 0x3000) Vector3fixMultiplyScalar(&direction,0x2000,&centerOffset);
    else Vector3fixMultiplyScalar(&direction,separation/2,&centerOffset);
    if (!isCenteredOnTarget) {
        Vector3fix_Add(&actorPosition,&centerOffset,&wantedCameraTarget);
        int height = actor->obj3D_.GetHeight();
        wantedCameraTarget.y = (int)((float)wantedCameraTarget.y + 0.75f*(float)height);
    } else {
        Vector3fixMultiplyScalar(&centerOffset,-0x1000,&centerOffset);
        Vector3fix_Add(&targetPosition,&centerOffset,&wantedCameraTarget);
        int height = target->obj3D_.GetHeight();
        wantedCameraTarget.y = (int)((float)wantedCameraTarget.y + 0.75f*(float)height);
    }
    if (wantedCameraTarget.y > 0x1000) wantedCameraTarget.y = 0x1000;
    Vector3i newCameraTarget, cameraTargetStep, currentCameraTarget(camera->target_10_);
    Vector3fix_Subtract(&wantedCameraTarget,&currentCameraTarget,&cameraTargetStep);
    int remainingDistance = Vector3fix_Length(&cameraTargetStep);
    Vector3fixMultiplyScalar(&cameraTargetStep,0xcc,&cameraTargetStep);
    int stepLength = Vector3fix_Length(&cameraTargetStep);
    if (data_ov000_02184270.maxTargetStep_10_ < stepLength)
        Vector3fixMultiplyScalar(&cameraTargetStep,fix32_Divide(data_ov000_02184270.maxTargetStep_10_,stepLength),&cameraTargetStep);
    Vector3fix_Add(&currentCameraTarget,&cameraTargetStep,&newCameraTarget);
    if (data_ov000_02184270.reachDelay_2_ == 0) {
        if (remainingDistance < 0x5000) camera->isTargetReached_261_ = 1;
    } else data_ov000_02184270.reachDelay_2_--;
    Vector3i orbit(camera->orbit_70_);
    int wantedYaw,yawDistance,otherSideYaw,otherSideYawDistance;
    if (!isCenteredOnTarget) {
        int directionYaw = fix32_Atan2(direction.x,direction.z);
        wantedYaw = fix32ReduceAngle0To2Pi((int)(11581.19921875f + (float)directionYaw));
        otherSideYaw = fix32ReduceAngle0To2Pi((int)((float)directionYaw - 11581.19921875f));
        yawDistance = fix32abs(fix32SignedAngleDistance(orbit.x,wantedYaw));
        otherSideYawDistance = fix32abs(fix32SignedAngleDistance(orbit.x,otherSideYaw));
    } else {
        int directionYaw = fix32_Atan2(direction.x,direction.z);
        wantedYaw = fix32ReduceAngle0To2Pi((int)(12868.0f + (11581.19921875f + (float)directionYaw)));
        otherSideYaw = fix32ReduceAngle0To2Pi((int)(12868.0f + ((float)directionYaw - 11581.19921875f)));
        yawDistance = fix32abs(fix32SignedAngleDistance(orbit.x,wantedYaw));
        otherSideYawDistance = fix32abs(fix32SignedAngleDistance(orbit.x,otherSideYaw));
    }
    if (yawDistance >= otherSideYawDistance) wantedYaw = otherSideYaw;
    int wantedHeight = 0x1000;
    int wantedDistance;
    if (data_ov000_02184270.viewChoice_0_ < 30) {
        float scaledSeparation = (float)Vector3fix_Distance(&actorPosition,&targetPosition);
        scaledSeparation *= 1.6f;
        wantedDistance = (int)scaledSeparation;
        if (wantedDistance < 0x7000) wantedDistance = 0x7000;
    } else {
        int viewIndex = (camera->actorIndex_262_ + camera->targetIndex_263_) % 3;
        wantedDistance = gBattleCameraDistanceTable_ov000_02183268[viewIndex];
        wantedHeight = gBattleCameraHeightTable_ov000_02183298[viewIndex];
    }
    int isYawOffsetSkipped = func_ov000_0216f728(camera->pAction_27c_);
    if (targetHeight > 0x2800) {
        wantedCameraTarget.y = targetHeight / 2;
        if (wantedCameraTarget.y < 0x2800) wantedCameraTarget.y = 0x2800;
        newCameraTarget.y = wantedCameraTarget.y;
        wantedHeight = data_ov000_02184270.tallTargetCameraHeight_8_;
        if (!isYawOffsetSkipped) wantedYaw = fix32ReduceAngle0To2Pi(wantedYaw + data_ov000_02184270.tallTargetYawOffset_c_);
        if (wantedDistance < 0x8000) wantedDistance = 0x8000;
    }
    int wantedRoll = gBattleCameraRollTable_ov000_0218325c[(camera->actorIndex_262_ + camera->targetIndex_263_) % 5];
    if (data_ov000_02183fc8) {
        camera->target_10_ = wantedCameraTarget;
        SetCameraOrbit_0202e5d8(camera,wantedYaw,wantedHeight,wantedDistance);
        SetCameraRoll_0202e874((unsigned char*)camera,wantedRoll);
        data_ov000_02183fc8 = 0;
    } else {
        if (newCameraTarget.y > 0x2000) newCameraTarget.y = 0x2000;
        camera->target_10_ = newCameraTarget;
        Vector3i newOrbit(orbit);
        int yawStep = (int)(0.05f*(float)fix32SignedAngleDistance(orbit.x,wantedYaw));
        int maxYawStep = data_ov000_02184270.maxYawStep_14_;
        if (maxYawStep < fix32abs(yawStep)) {
            if (yawStep > 0) yawStep = maxYawStep;
            else yawStep = -maxYawStep;
        }
        newOrbit.x = fix32ReduceAngle0To2Pi(orbit.x+yawStep);
        newOrbit.y = (int)((float)orbit.y + 0.02f*(float)(wantedHeight-orbit.y));
        newOrbit.z = (int)((float)orbit.z + 0.02f*(float)(wantedDistance-orbit.z));
        SetCameraOrbitFromArray_0202e694(camera,&newOrbit.x);
        int rollStep, maxRollStep;
        int roll = GetCameraRoll_0202e88c(camera);
        float rollDifference = (float)fix32SignedAngleDistance(roll,wantedRoll);
        rollDifference *= 0.1f;
        rollStep = (int)rollDifference;
        maxRollStep = data_ov000_02184270.maxRollStep_4_;
        if (maxRollStep < fix32abs(rollStep)) {
            if (rollStep > 0) rollStep = maxRollStep;
            else rollStep = -maxRollStep;
        }
        if (rollStep) SetCameraRoll_0202e874((unsigned char*)camera,(short)fix32ReduceAngle0To2Pi(rollStep+roll));
    }
}
