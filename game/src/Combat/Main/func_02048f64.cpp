#include <globaldefs.h>
#include "Combat/FormationPosition.h"
#include "GameState/GameState.h"
#include "Graphics/Vector.h"

struct Struct_02048e2c_2 {
    char unknown_0_[0x1c];
    unsigned char unknown_1c_;
    unsigned char destinationCell_1d_;
    unsigned char unknown_1e_;
    unsigned char pathExtensionCell_1f_;
    unsigned int flags_20_;
    unsigned char pathCells_24_[0x10];
    unsigned char pathCellCount_34_;
    char unknown_35_[0x3];
    int pathProgress_38_;
    short pathSpeedScale_3c_;
    char unknown_3e_[0x2];
    int pathStart_40_[3];
};

struct Struct_02048e2c {
    char unknown_0_[0x44];
    Vector3i position_44_;
    char unknown_50_[0x6e];
    unsigned char motion_be_;
    char unknown_bf_[0x7d];
    Struct_02048e2c_2* pBattleState_13c_;
};

extern "C" int IsCombatantOnBattlefield_02049ee8(unsigned char*);
struct Struct_02048f64_2;
extern "C" void func_020494c0(Struct_02048f64_2*);
struct Struct_02033b58;
extern "C" void SetMotionKeepingAnimation_02033b58(Struct_02033b58*, unsigned char);
struct Struct_02033b68;
extern "C" void SetMotionIfDifferent_02033b68(Struct_02033b68*, int);
struct Struct_02048f64_3;
extern "C" void func_02049520(Struct_02048f64_3*);
struct Struct_02048f64;
extern "C" void func_02049a74(Struct_02048f64*);
struct Combatant_02048c90;
extern "C" void ClearCombatantPath_02048c90(Combatant_02048c90*);
extern "C" void SetCombatantCell_02049390(unsigned char*, unsigned char);
struct Struct_02010604;
extern "C" void SetMotion_02033b88(Struct_02010604*, int);
struct Struct_02033834_2;
extern "C" void SetFacing_02033834(Struct_02033834_2*, int);
extern "C" Vector3i func_ov025_021ee488(Vector3i* arg0, int arg1, int arg2);

static inline CellPosition_02048cf0 inline_02048e2c_2(const int& arg0) {
    return GetCellPosition_ov000_0216f74c(const_cast<int*>(&arg0));
}

// USA: MoveCombatantAlongPath_02048f64
extern "C" ARM void MoveCombatantAlongPath_02048f64(Struct_02048e2c* combatant) {
    if (!(combatant->pBattleState_13c_->flags_20_ & 0x10)) {
        return;
    }
    fix32_t progressDelta;
    GameState* gameState            = GameState::GetInstance();
    Struct_02048e2c_2* battleState = combatant->pBattleState_13c_;
    int pathCellCount                = battleState->pathCellCount_34_;
    unsigned char* pathCells     = battleState->pathCells_24_;
    if (pathCellCount == 0) {
        battleState->flags_20_ &= ~0x10;
        return;
    }
    progressDelta             = FIX32_MULTIPLY((short)gameState->GetAnimationDeltaTime(), 0xcc);
    fix32_t pathProgress = battleState->pathProgress_38_;
    if (pathProgress < 0) {
        battleState->pathProgress_38_ = pathProgress + progressDelta;
        return;
    }

    Vector3i pathPoints[16];
    int i;
    for (i = 0; i < pathCellCount; i++) {
        CellPosition_02048cf0 cellPosition = inline_02048e2c_2(pathCells[i]);
        pathPoints[i].x       = cellPosition.x_0_;
        pathPoints[i].y       = 0xcc;
        pathPoints[i].z       = cellPosition.z_4_;
    }
    int startZ  = battleState->pathStart_40_[2];
    int startX  = battleState->pathStart_40_[0];
    pathPoints[0].x = startX;
    pathPoints[0].y = 0xcc;
    pathPoints[0].z = startZ;

    int pointCount = pathCellCount;
    if (battleState->pathExtensionCell_1f_ != 0xff) {
        CellPosition_02048cf0 extensionPosition = inline_02048e2c_2(battleState->pathExtensionCell_1f_);
        pathPoints[pathCellCount].x   = extensionPosition.x_0_;
        pathPoints[pathCellCount].y   = 0xcc;
        pathPoints[pathCellCount].z   = extensionPosition.z_4_;
        pointCount                 = pathCellCount + 1;
    }
    if (pointCount < 4) {
        int lastPointIndex = pointCount - 1;
        for (int j = pointCount; j < 4; j++) {
            pathPoints[j] = pathPoints[lastPointIndex];
        }
        pointCount = 4;
    }

    int segmentIndex       = (int)((float)battleState->pathProgress_38_ / 4096.0f);
    Vector3i segmentStart    = pathPoints[segmentIndex];
    Vector3i segmentEnd    = pathPoints[segmentIndex + 1];
    fix32_t segmentRate = fix32_Divide(0x3000, Vector3fix_Distance(&segmentStart, &segmentEnd));
    fix32_t fullSpeedStep   = FIX32_MULTIPLY(segmentRate, progressDelta);
    int lastCellIndex  = pathCellCount - 1;
    if (battleState->pathSpeedScale_3c_ < 0x1000) {
        battleState->pathSpeedScale_3c_ += 0xcc;
    }
    fix32_t progressStep   = FIX32_MULTIPLY(fullSpeedStep, battleState->pathSpeedScale_3c_);
    int isTurning    = 1;
    fix32_t remainingStep = FIX32_MULTIPLY((lastCellIndex << 12) - pathProgress, 0x333);
    if (remainingStep < progressStep) {
        progressStep = remainingStep;
        if (IsCombatantOnBattlefield_02049ee8((unsigned char*)combatant)) {
            if (combatant->motion_be_ != 0) {
                func_020494c0((Struct_02048f64_2*)combatant);
            }
            SetMotionKeepingAnimation_02033b58((Struct_02033b58*)combatant, 0);
            isTurning = 0;
        }
    } else if (IsCombatantOnBattlefield_02049ee8((unsigned char*)combatant)) {
        SetMotionIfDifferent_02033b68((Struct_02033b68*)combatant, 1);
    }

    short animationSpeed = progressStep * 12;
    if (animationSpeed < 0xc00) {
        animationSpeed = 0xc00;
    } else if (animationSpeed > 0x1400) {
        animationSpeed = 0x1400;
    }
    ((Object3D*)combatant)->SetAnimationPlaybackSpeed(animationSpeed, 0);
    battleState->pathProgress_38_ = pathProgress + progressStep;

    Vector3i newPosition;
    if (remainingStep > 4) {
        newPosition = func_ov025_021ee488(pathPoints, pointCount, pathProgress + progressStep);
    } else {
        newPosition = pathPoints[lastCellIndex];
        if (IsCombatantOnBattlefield_02049ee8((unsigned char*)combatant) && (combatant->pBattleState_13c_->flags_20_ & 0x40)) {
            func_02049520((Struct_02048f64_3*)combatant);
            func_02049a74((Struct_02048f64*)combatant);
        }
        ClearCombatantPath_02048c90((Combatant_02048c90*)combatant);
        ((Object3D*)combatant)->SetAnimationPlaybackSpeed(0x1000, 500);
        SetCombatantCell_02049390((unsigned char*)combatant, battleState->destinationCell_1d_);
        if (IsCombatantOnBattlefield_02049ee8((unsigned char*)combatant) && combatant->motion_be_ == 1) {
            SetMotion_02033b88((Struct_02010604*)combatant, 0);
        }
        func_020494c0((Struct_02048f64_2*)combatant);
        isTurning = 0;
    }

    Vector3i oldPosition = combatant->position_44_;
    Vector3i moveDirection;
    Vector3fix_Subtract(&newPosition, &oldPosition, &moveDirection);
    Vector3fix_Normalize(&moveDirection, &moveDirection);
    fix32_t facingAngle   = fix32ReduceAngle0To2Pi(fix32_Atan2(moveDirection.x, moveDirection.z));
    combatant->position_44_ = newPosition;
    if (isTurning) {
        SetFacing_02033834((Struct_02033834_2*)combatant, facingAngle);
    }
}
