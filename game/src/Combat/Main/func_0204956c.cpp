#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/FormationPosition.h"
#include "Graphics/Vector.h"
#include "std_library_functions.h"

struct Struct_0204956c {
    unsigned char unknown_0_[0x20];
    unsigned int flags_20_;
    unsigned char unknown_24_[0x2a];
    unsigned char sidestepDirection_4e_, remainingStepCount_4f_;
    short sidestepSpeed_50_;
    unsigned short sidestepDelay_52_;
    unsigned char sidestepCount_54_, unknown_55_, isOnBattlefield_56_;
};
struct Struct_0204956c_2 { GameObject gameObject_0_; Struct_0204956c* pBattleState_13c_; };
struct Struct_02107850 { Vector3i segmentStart_0_, segmentEnd_c_; int radius_18_; unsigned char isActive_1c_; };
struct Struct_02010088;
struct Struct_02048f64_2;
extern "C" int IsCombatantShownIncapacitated_02048c68(unsigned char*);
extern "C" int IsDead_02010088(Struct_02010088*);
extern "C" void StopCombatantSidestep_02049ae4(unsigned char*);
extern "C" int IsCombatantOnBattlefield_02049ee8(unsigned char*);
extern "C" int func_020494a0(unsigned char*);
extern "C" int GetCombatantCell_020493a4(unsigned char*);
extern "C" void func_020494c0(Struct_02048f64_2*);
extern "C" int GetDistanceToSegment_02031468(Vector3i*, Vector3i*, Vector3i*, Vector3i*);
extern "C" Struct_02107850 data_02107850;
namespace ClipAlias0204956c { extern "C" Struct_02107850 data_02107850; }
extern const Vector3i data_020e7b3c;
extern const Vector3i data_020e7b30;
struct Struct_020e7b54 { int delays_0_[3]; };
extern const Struct_020e7b54 data_020e7b54;
extern const char gSidestepAnimationName_020f01a4[];
void Vector3fixMultiplyScalar(const Vector3i*, int, Vector3i*);

static inline CellPosition_02048cf0 inline_0204956c(const int& arg0) {
    return GetCellPosition_ov000_0216f74c(const_cast<int*>(&arg0));
}

// USA: UpdateCombatantSidestep_0204956c
extern "C" ARM void UpdateCombatantSidestep_0204956c(Struct_0204956c_2* combatant) {
    unsigned char* combatantBytes = reinterpret_cast<unsigned char*>(combatant);
    if (!(combatant->pBattleState_13c_->flags_20_ & 4)) return;
    if (!combatant->pBattleState_13c_->isOnBattlefield_56_ || IsCombatantShownIncapacitated_02048c68(combatantBytes) || IsDead_02010088(reinterpret_cast<Struct_02010088*>(combatant))) {
        StopCombatantSidestep_02049ae4(combatantBytes);
        return;
    }
    if (!IsCombatantOnBattlefield_02049ee8(combatantBytes)) return;
    GameState* gameState = GameState::GetInstance();
    Struct_0204956c* battleState = combatant->pBattleState_13c_;
    Object3D* object3D = &combatant->gameObject_0_.obj3D_;
    if (battleState->sidestepDelay_52_) {
        int deltaTime = gameState->GetEffectiveDeltaTime();
        if (deltaTime < battleState->sidestepDelay_52_) {
            battleState->sidestepDelay_52_ -= deltaTime;
            return;
        }
        battleState->sidestepDelay_52_ = 0;
    }
    if (!battleState->remainingStepCount_4f_) {
        int objectIndex = object3D->unknown_4_;
        int directionSeed = objectIndex + func_020494a0(combatantBytes) + battleState->sidestepCount_54_;
        int targetIndex = func_020494a0(combatantBytes);
        if (targetIndex == 0xff) { StopCombatantSidestep_02049ae4(combatantBytes); return; }
        GameObject* target = gameState->GetCombatantByIndex(targetIndex);
        if (!target) { StopCombatantSidestep_02049ae4(combatantBytes); return; }
        Struct_02107850* attackPath = &ClipAlias0204956c::data_02107850;
        if (data_02107850.isActive_1c_) {
            Vector3i segmentStart = attackPath->segmentStart_0_;
            Vector3i segmentEnd = attackPath->segmentEnd_c_;
            Vector3i point = object3D->position_;
            Vector3i nearestPoint;
            int distance = GetDistanceToSegment_02031468(&segmentStart, &segmentEnd, &point, &nearestPoint);
            if (distance < attackPath->radius_18_ + (object3D->GetRadius() >> 1) + 0x2000) {
                StopCombatantSidestep_02049ae4(combatantBytes);
                return;
            }
        }
        CellPosition_02048cf0 cellPosition = inline_0204956c(GetCombatantCell_020493a4(combatantBytes));
        Vector3i cellCenter = data_020e7b3c;
        cellCenter.x = cellPosition.x_0_;
        cellCenter.z = cellPosition.z_4_;
        Vector3i targetPosition = target->obj3D_.position_;
        Vector3i combatantPosition = object3D->position_;
        Vector3i cellToCombatant, cellToTarget;
        Vector3fix_Subtract(&combatantPosition, &cellCenter, &cellToCombatant);
        Vector3fix_Subtract(&targetPosition, &cellCenter, &cellToTarget);
        Vector3fix_Normalize(&cellToCombatant, &cellToCombatant);
        Vector3fix_Normalize(&cellToTarget, &cellToTarget);
        int isAlongTargetLine = directionSeed % 2;
        if (isAlongTargetLine) {
            if (Vector3fix_InnerProduct(&cellToCombatant, &cellToTarget) > 0) battleState->sidestepDirection_4e_ = 1;
            else battleState->sidestepDirection_4e_ = 0;
        } else {
            Vector3i crossProduct;
            Vector3fix_CrossProduct(&cellToCombatant, &cellToTarget, &crossProduct);
            if (crossProduct.y > 0) battleState->sidestepDirection_4e_ = 2;
            else battleState->sidestepDirection_4e_ = 3;
        }
        battleState->remainingStepCount_4f_ = isAlongTargetLine + 1;
        BCFG::AnimationRecord* animationRecord = object3D->GetLoadedAnimationRecord(gSidestepAnimationName_020f01a4);
        if (animationRecord) {
            unsigned int animationFrameCount = (unsigned int)((float)fix32_Divide(animationRecord->endTime - animationRecord->startTime, animationRecord->frameRate) / 4096.0f);
            battleState->sidestepSpeed_50_ = 0xc00 / (animationFrameCount * 17);
        }
        object3D->MaybeSetRegularAnimation(gSidestepAnimationName_020f01a4, 1);
        func_020494c0(reinterpret_cast<Struct_02048f64_2*>(combatant));
        return;
    }
    int targetIndex = func_020494a0(combatantBytes);
    if (targetIndex == 0xff) { StopCombatantSidestep_02049ae4(combatantBytes); return; }
    GameObject* target = gameState->GetCombatantByIndex(targetIndex);
    if (!target) { StopCombatantSidestep_02049ae4(combatantBytes); return; }
    Vector3i position = object3D->position_;
    Vector3i targetPosition = target->obj3D_.position_;
    Vector3i direction;
    Vector3fix_Subtract(&targetPosition, &position, &direction);
    Vector3i upVector = data_020e7b30;
    switch (battleState->sidestepDirection_4e_) {
    case 0: Vector3fix_Normalize(&direction, &direction); break;
    case 1:
        Vector3fixMultiplyScalar(&direction, -0x1000, &direction);
        Vector3fix_Normalize(&direction, &direction);
        break;
    case 2:
        Vector3fix_Normalize(&direction, &direction);
        Vector3fix_CrossProduct(&direction, &upVector, &direction);
        Vector3fixMultiplyScalar(&direction, -0x1000, &direction);
        break;
    case 3:
        Vector3fix_Normalize(&direction, &direction);
        Vector3fix_CrossProduct(&direction, &upVector, &direction);
        break;
    default: StopCombatantSidestep_02049ae4(combatantBytes); break;
    }
    int deltaTime = gameState->GetEffectiveDeltaTime();
    Vector3i displacement;
    Vector3fixMultiplyScalar(&direction, battleState->sidestepSpeed_50_ * deltaTime, &displacement);
    Vector3fix_Add(&position, &displacement, &position);
    object3D->position_ = position;
    if (object3D->HasAnimationStopped()) {
        --battleState->remainingStepCount_4f_;
        if (!battleState->remainingStepCount_4f_) {
            int objectIndex = object3D->unknown_4_;
            int delaySeed = objectIndex + func_020494a0(combatantBytes) + battleState->sidestepCount_54_;
            Struct_020e7b54 sidestepDelays = data_020e7b54;
            battleState->sidestepDelay_52_ = sidestepDelays.delays_0_[delaySeed % 3];
            ++battleState->sidestepCount_54_;
        } else {
            object3D->StopCurrentAnimation();
            object3D->MaybeSetRegularAnimation(gSidestepAnimationName_020f01a4, 1);
            func_020494c0(reinterpret_cast<Struct_02048f64_2*>(combatant));
        }
    } else if (object3D->activeAnimationRecord_ && strcmp(object3D->activeAnimationRecord_->name, gSidestepAnimationName_020f01a4)) {
        StopCombatantSidestep_02049ae4(combatantBytes);
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
