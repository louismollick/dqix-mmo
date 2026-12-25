#include <globaldefs.h>
#include "GameState/GameState.h"

struct ActionActor_ov000_02160094 { char unknown_0_[0x20]; unsigned short combatantIndex_20_; };
struct ActionTarget_ov000_021600f8 { char unknown_0_[0xe]; short unknown_e_; };
struct BattleAction_ov000_0215440c_2 { char unknown_0_[0x10]; ActionActor_ov000_02160094* pFirstActor_10_; };
struct BattleAction_ov000_0215440c;
struct Struct_ov025_021e2ca4 { char unknown_0_[8]; short moveStartTime_8_; short moveEndTime_a_; int gapDistance_c_; };
struct Struct_ov025_021dcf14_8 {
    int motionType_0_;
    int delayMs_4_;
    unsigned short unknown_8_;
    unsigned short durationMs_a_;
    union { Vector3i unknown_0_; unsigned short unknown1_0_; } goal_c_;
    Struct_ov025_021dcf14_8* pNext_18_;
};
struct Struct_ov025_021dcf14_7;
extern "C" ActionActor_ov000_02160094* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2*, int);
extern "C" ActionTarget_ov000_021600f8* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c*, int);
extern "C" void ClearCombatantMotion_ov025_021de110(void*);
extern "C" void QueueCombatantMotion_ov025_021eee48(Struct_ov025_021dcf14_7*, Struct_ov025_021dcf14_8*);
extern "C" int func_ov025_021df9f4(GameObject*);
extern "C" void FaceGameObject_02033920(GameObject*, int, int);

// USA: RunBACTApproachTargetCommand_ov025_021e2ca4
extern "C" ARM int RunBACTApproachTargetCommand_ov025_021e2ca4(Struct_ov025_021e2ca4* command, BattleAction_ov000_0215440c_2* action, Struct_ov025_021dcf14_7* motionQueue) {
    ActionActor_ov000_02160094* actor = GetActionActor_ov000_02160094(action, 0);
    if (!actor) return 0;
    int actorIndex = actor->combatantIndex_20_;
    GameState* gameState = GameState::GetInstance();
    GameObject* actorObject = gameState->GetCombatantByIndex(actorIndex);
    BCFG* animationConfig = actorObject->obj3D_.GetCurrentAnimationConfig();
    int animationIndex = actorObject->obj3D_.activeAnimationIndex_;
    if (!animationConfig) return 1;
    BCFG::AnimationRecord* animationRecord = animationConfig->GetAnimationRecord(animationIndex);
    if (!animationRecord) return 0;
    ActionTarget_ov000_021600f8* target = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, 0);
    if (!target) return 1;
    GameObject* targetObject = gameState->GetCombatantByIndex(target->unknown_e_);
    if (animationRecord && targetObject) {
        int animationMs = (int)(16.666f * (float)fix32_Divide(animationRecord->endTime - animationRecord->startTime, animationRecord->frameRate) / 4096.0f);
        short moveStartTime = command->moveStartTime_8_;
        int moveDurationMs = (int)((float)animationMs * ((float)(command->moveEndTime_a_ - moveStartTime) / 4096.0f));
        int moveDelayMs = 0;
        if (actorObject->obj3D_.normalizedAnimationTime_ < moveStartTime) {
            moveDelayMs = (int)(((long long)animationMs * (moveStartTime - actorObject->obj3D_.normalizedAnimationTime_) + 0x800) >> 12);
        }
        Vector3fix targetPosition = targetObject->obj3D_.position_;
        Vector3fix actorPosition = actorObject->obj3D_.position_;
        int actorHalfRadius = actorObject->obj3D_.GetRadius() / 2;
        int targetHalfRadius = targetObject->obj3D_.GetRadius() / 2;
        int moveDistance = Vector3fix_Distance(&actorPosition, &targetPosition) - actorHalfRadius - targetHalfRadius - command->gapDistance_c_;
        Vector3fix direction;
        Vector3fix_Subtract(&targetPosition, &actorPosition, &direction);
        Vector3fix_Normalize(&direction, &direction);
        Vector3fix moveOffset;
        Vector3fixMultiplyScalar(&direction, moveDistance, &moveOffset);
        Vector3fix destination;
        Vector3fix_Add(&actorPosition, &moveOffset, &destination);
        Struct_ov025_021dcf14_8 motion;
        ClearCombatantMotion_ov025_021de110(&motion);
        motion.motionType_0_ = 0;
        motion.delayMs_4_ = moveDelayMs;
        motion.unknown_8_ = actor->combatantIndex_20_;
        motion.durationMs_a_ = moveDurationMs;
        motion.goal_c_.unknown_0_ = destination;
        QueueCombatantMotion_ov025_021eee48(motionQueue, &motion);
        int facingAngle = fix32_Atan2(direction.x, direction.z);
        int turnDurationMs = 250;
        if (moveDurationMs < turnDurationMs) turnDurationMs = moveDurationMs;
        motion.motionType_0_ = 1;
        motion.durationMs_a_ = turnDurationMs;
        motion.goal_c_.unknown1_0_ = facingAngle;
        if (action->pFirstActor_10_) motion.unknown_8_ = action->pFirstActor_10_->combatantIndex_20_;
        else motion.unknown_8_ = 0;
        QueueCombatantMotion_ov025_021eee48(motionQueue, &motion);
        motion.motionType_0_ = 1;
        motion.unknown_8_ = actor->combatantIndex_20_;
        motion.durationMs_a_ = moveDurationMs;
        motion.goal_c_.unknown1_0_ = fix32_Atan2(direction.x, direction.z);
        QueueCombatantMotion_ov025_021eee48(motionQueue, &motion);
        if (func_ov025_021df9f4(targetObject)) FaceGameObject_02033920(targetObject, actor->combatantIndex_20_, 1);
    }
    return 1;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
