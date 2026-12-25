#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"

struct Struct_02033834_2;
struct Struct_02033f44;
struct Struct_ov017_0218e210 { char unknown_0_[0x24]; Vector3fix normal_24_; };
struct Struct_ov017_0218e210_2 { char unknown_0_[0xae]; short targetFacing_ae_; };
extern "C" void UpdateFieldPartyMember_02037d88(GameObject*);
extern "C" int GetOwnPartyLeaderObjectIndex_020100b0(GameState*);
extern "C" int func_ov017_0218df50(void*, void*);
extern "C" int UpdatePotOrBarrelContact_ov017_0218dfd8(GameObject*);
extern "C" void UpdateGameObjectCollision_ov017_0219344c(GameObject*, int, const Vector3fix*, int, int*, int*);
extern "C" Struct_ov017_0218e210* GetCollidedWallTriangle_02033f44(Struct_02033f44*);
extern "C" int func_02039dcc(unsigned char*);
extern "C" void func_02039dbc(unsigned char*);
extern "C" void SetFacing_02033834(Struct_02033834_2*, int);

// USA: MoveFieldPartyMember_ov017_0218e210
extern "C" ARM void MoveFieldPartyMember_ov017_0218e210(int objectIndex, int isCollisionEnabled) {
    GameState* gameState = GameState::GetInstance();
    GameObject* partyMember = gameState->GetGameObjectByIndex(objectIndex);
    if (!partyMember || partyMember->obj3D_.GetFlag(0x200)) return;
    Vector3fix previousPosition = partyMember->obj3D_.position_;
    UpdateFieldPartyMember_02037d88(partyMember);
    if (!isCollisionEnabled) return;
    Vector3fix movedPosition = partyMember->obj3D_.position_;
    int movedDistance = Vector3fix_Distance(&previousPosition, &movedPosition);
    int memberObjectIndex = partyMember->obj3D_.unknown_4_;
    int stepCount = 1;
    if (memberObjectIndex == GetOwnPartyLeaderObjectIndex_020100b0(gameState) && !(partyMember->obj3D_.unknown_0_ & 0x8000) && movedDistance > 0x333) stepCount = 2;
    int isTouchingNPC = 0;
    int isTouchingNPCOrPot = 0;
    if (stepCount == 1 && objectIndex == GetOwnPartyLeaderObjectIndex_020100b0(gameState)) {
        isTouchingNPC |= func_ov017_0218df50(partyMember, 0);
        isTouchingNPCOrPot |= isTouchingNPC;
        isTouchingNPCOrPot |= UpdatePotOrBarrelContact_ov017_0218dfd8(partyMember);
    }
    UpdateGameObjectCollision_ov017_0219344c(partyMember, 1, &previousPosition, stepCount, &isTouchingNPC, &isTouchingNPCOrPot);
    Struct_ov017_0218e210* wallTriangle = GetCollidedWallTriangle_02033f44((Struct_02033f44*)partyMember);
    int isMoveReverted = 0;
    int isStillTouchingNPC = 0;
    if (isTouchingNPCOrPot && wallTriangle) {
        if (!func_02039dcc((unsigned char*)partyMember)) {
            int isStillBlocked = 0;
            isStillTouchingNPC |= func_ov017_0218df50(partyMember, 0);
            isStillBlocked |= isStillTouchingNPC;
            isStillBlocked |= UpdatePotOrBarrelContact_ov017_0218dfd8(partyMember);
            partyMember->obj3D_.position_ = partyMember->obj3D_.position_;
            if (isStillBlocked) isMoveReverted = 1;
            if (isMoveReverted) {
                partyMember->obj3D_.position_ = previousPosition;
                if (isMoveReverted && isTouchingNPC && isStillTouchingNPC) {
                    int isTouchingNPCAtStart = func_ov017_0218df50(partyMember, 0);
                    partyMember->obj3D_.position_ = previousPosition;
                    if (isTouchingNPCAtStart) func_ov017_0218df50(partyMember, (void*)1);
                }
            }
        }
    } else {
        if (!wallTriangle) func_02039dbc((unsigned char*)partyMember);
        if (wallTriangle && !func_02039dcc((unsigned char*)partyMember)) {
            int isStillBlocked = 0;
            isStillTouchingNPC |= func_ov017_0218df50(partyMember, 0);
            isStillBlocked |= isStillTouchingNPC;
            isStillBlocked |= UpdatePotOrBarrelContact_ov017_0218dfd8(partyMember);
            partyMember->obj3D_.position_ = partyMember->obj3D_.position_;
            if (isStillBlocked) {
                isMoveReverted = 1;
                partyMember->obj3D_.position_ = previousPosition;
            }
        }
        if (wallTriangle && !isMoveReverted) {
            int hasMoveAngle = 0;
            int moveAngle;
            if (Vector3fix_Distance(&previousPosition, &partyMember->obj3D_.position_) >= 0x28) {
                Vector3fix moveDirection;
                Vector3fix_Subtract(&partyMember->obj3D_.position_, &previousPosition, &moveDirection);
                Vector3fix_Normalize(&moveDirection, &moveDirection);
                hasMoveAngle = 1;
                moveAngle = fix32_Atan2(moveDirection.x, moveDirection.z);
            }
            if (hasMoveAngle) {
                Vector3fix wallNormal = wallTriangle->normal_24_;
                wallNormal.y = 0;
                Vector3fix_Normalize(&wallNormal, &wallNormal);
                int wallNormalAngle = fix32_Atan2(wallNormal.x, wallNormal.z);
                int facing = ((Struct_ov017_0218e210_2*)partyMember)->targetFacing_ae_;
                int angleFromWall = fix32SignedAngleDistance(wallNormalAngle, facing);
                int absAngleFromWall = fix32abs(angleFromWall);
                if ((float)absAngleFromWall < 10294.4f) {
                    if (absAngleFromWall > 0x1922) {
                        if (angleFromWall > 0) facing = fix32ReduceAngle0To2Pi((int)(6772.632f + (float)wallNormalAngle));
                        else facing = fix32ReduceAngle0To2Pi((int)((float)wallNormalAngle - 6772.632f));
                    }
                    if ((float)fix32abs(fix32SignedAngleDistance(facing, moveAngle)) < 643.4f) SetFacing_02033834((Struct_02033834_2*)partyMember, facing);
                }
            }
        }
    }
    Vector3fix displacement;
    Vector3fix_Subtract(&partyMember->obj3D_.position_, &previousPosition, &displacement);
    if (fix32abs(displacement.x) <= 4 && fix32abs(displacement.y) <= 4 && fix32abs(displacement.z) <= 4) partyMember->obj3D_.position_ = previousPosition;
    int resolvedDistance = Vector3fix_Distance(&previousPosition, &partyMember->obj3D_.position_);
    if (movedDistance > 0 && movedDistance < resolvedDistance) {
        Vector3fix limitedDisplacement;
        Vector3fix_Subtract(&partyMember->obj3D_.position_, &previousPosition, &limitedDisplacement);
        Vector3fix_Normalize(&limitedDisplacement, &limitedDisplacement);
        Vector3fixMultiplyScalar(&limitedDisplacement, movedDistance, &limitedDisplacement);
        Vector3fix limitedPosition;
        Vector3fix_Add(&previousPosition, &limitedDisplacement, &limitedPosition);
        partyMember->obj3D_.position_ = limitedPosition;
    }
}
