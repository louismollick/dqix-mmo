#include <globaldefs.h>
#include "GameState/GameState.h"

struct BattleAction_ov000_0215440c_2;
struct BattleAction_ov000_0215440c;
struct ActionActor_ov000_02160094 { char unknown_0_[0x20]; unsigned short combatantIndex_20_; };
struct ActionTarget_ov000_021600f8 { char unknown_0_[0xe]; short unknown_e_; };
struct Struct_ov025_021ef9a8 { int unknown_0_[6]; };
struct Struct_ov025_021ef988_24 { char unknown_0_[0x20]; int commandStep_20_; };
struct Struct_ov025_021e6a08 { int unknown_0_, unknown_4_, gapDistance_8_; };
struct Combatant_02048c90;
struct Struct_02010604 { Object3D unknown_0_; char unknown_ac_[0x14]; unsigned char animationIndex_c0_; };
struct Struct_ov023_021f2a48 { char statusFlags_0_[0x14]; unsigned int statusFlags_14_; };
extern "C" ActionActor_ov000_02160094* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2*, int);
extern "C" ActionTarget_ov000_021600f8* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c*, int);
extern "C" void ResetBACTCommandState_ov025_021e3158(Struct_ov025_021ef9a8*);
extern "C" void StopCombatantSidestep_02049ae4(unsigned char*);
extern "C" int IsCombatantFacingFixed_02048c10(unsigned char*);
extern "C" int IsAsleep_020882f8(unsigned char*);
extern "C" void FaceGameObject_02033920(GameObject*, int, int);
extern "C" int SetMotion_02033b88(Struct_02010604*, int);
extern "C" void ClearCombatantPath_02048c90(Combatant_02048c90*);
extern Struct_ov025_021ef9a8 data_ov025_021ef9a8;
extern Struct_ov025_021ef988_24 data_ov025_021ef988;

// USA: RunBACTMoveToTargetCommand_ov025_021e6a08
extern "C" ARM int RunBACTMoveToTargetCommand_ov025_021e6a08(Struct_ov025_021e6a08* command, BattleAction_ov000_0215440c_2* action) {
    GameState* gameState = GameState::GetInstance();
    ActionActor_ov000_02160094* actor = GetActionActor_ov000_02160094(action, 0);
    ActionTarget_ov000_021600f8* target = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, 0);
    if (!actor || !target) { ResetBACTCommandState_ov025_021e3158(&data_ov025_021ef9a8); return 1; }
    GameObject* actorObject = gameState->GetCombatantByIndex(actor->combatantIndex_20_);
    GameObject* targetObject = gameState->GetCombatantByIndex(target->unknown_e_);
    if (!actorObject || !targetObject) { ResetBACTCommandState_ov025_021e3158(&data_ov025_021ef9a8); return 1; }
    int isFirstCall = 0;
    if (data_ov025_021ef988.commandStep_20_ == 0) {
        StopCombatantSidestep_02049ae4((unsigned char*)actorObject);
        isFirstCall = 1;
        if (!IsCombatantFacingFixed_02048c10((unsigned char*)targetObject) && !(((Struct_ov023_021f2a48*)targetObject->currentStats_)->statusFlags_14_ & 8) && !IsAsleep_020882f8((unsigned char*)targetObject->currentStats_)) {
            FaceGameObject_02033920(targetObject, actor->combatantIndex_20_, isFirstCall);
        }
        data_ov025_021ef988.commandStep_20_ = 1;
    }
    if (data_ov025_021ef988.commandStep_20_ == 1) {
        Vector3i actorPosition = actorObject->obj3D_.position_;
        Vector3i targetPosition = targetObject->obj3D_.position_;
        int radiusSum = actorObject->obj3D_.GetRadius() + targetObject->obj3D_.GetRadius();
        int stopDistance = command->gapDistance_8_ + radiusSum / 2;
        int distance = Vector3fix_Distance(&actorPosition, &targetPosition);
        if (!distance) { ResetBACTCommandState_ov025_021e3158(&data_ov025_021ef9a8); return 1; }
        if (distance < stopDistance) { ResetBACTCommandState_ov025_021e3158(&data_ov025_021ef9a8); return 1; }
        Vector3i actorToTarget;
        Vector3fix_Subtract(&targetPosition, &actorPosition, &actorToTarget);
        stopDistance = distance - stopDistance;
        Vector3i moveOffset;
        Vector3fixMultiplyScalar(&actorToTarget, fix32_Divide(stopDistance, distance), &moveOffset);
        Vector3i destination;
        Vector3fix_Add(&actorPosition, &moveOffset, &destination);
        Vector3i step;
        Vector3fix_Subtract(&destination, &actorPosition, &step);
        Vector3fixMultiplyScalar(&step, fix32_Divide(0x1000, 0x4000), &step);
        int stepLength = Vector3fix_Length(&step);
        if (stepLength > 0x333) Vector3fixMultiplyScalar(&step, fix32_Divide(0x333, stepLength), &step);
        else if (((Struct_02010604*)actorObject)->animationIndex_c0_ != 6) SetMotion_02033b88((Struct_02010604*)actorObject, 0);
        Vector3i newPosition;
        Vector3fix_Add(&actorPosition, &step, &newPosition);
        actorObject->obj3D_.position_ = newPosition;
        if (stopDistance < 0x28 || (!isFirstCall && ((Struct_02010604*)actorObject)->animationIndex_c0_ == 0)) {
            SetMotion_02033b88((Struct_02010604*)actorObject, 0);
            ResetBACTCommandState_ov025_021e3158(&data_ov025_021ef9a8);
            return 1;
        }
    }
    if (isFirstCall) {
        ClearCombatantPath_02048c90((Combatant_02048c90*)actorObject);
        if (((Struct_02010604*)actorObject)->animationIndex_c0_ != 6) SetMotion_02033b88((Struct_02010604*)actorObject, 1);
    }
    return 0;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
