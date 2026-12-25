#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_020341e0 func_02034104
#endif

struct Struct_02077788 {
    Object3D obj3D_0_;
    char unknown_ac_[2];
    short targetFacing_ae_;
    char unknown_b0_[0xb2 - 0xb0];
    unsigned short moveSpeed_b2_;
    unsigned short maxMoveSpeed_b4_;
    char unknown_b6_[0x154 - 0xb6];
    int searchWaitTime_154_;
    char unknown_158_[0x166 - 0x158];
    unsigned short targetObjectIndex_166_;
    char unknown_168_[0x17b - 0x168];
    unsigned char hasReachedOrLostTarget_17b_;
};

extern "C" void* func_0202ae18(void);
extern "C" Vector3fix func_020341e0(void* arg0);
extern "C" int func_020322c0(int arg0, int* arg1, int arg2);
extern "C" void SendFieldMonsterIdleState_020794f8(void* monster, int hasReachedOrLostTarget, int isStoppedByWall);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
struct LocalWireless_0202c1a4;
struct Struct_02033f44;
struct Struct_02033834_2;
struct Struct_02033b68;
struct Struct_02077788_2;
extern "C" int GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);
extern "C" int GetCollidedWallTriangle_02033f44(struct Struct_02033f44* object);
extern "C" void SetFacing_02033834(struct Struct_02033834_2* object, int angle);
extern "C" void SetMotionIfDifferent_02033b68(struct Struct_02033b68* object, int motion);
extern "C" void SetFieldMonsterState_02076ccc(void* monster, int state);
extern "C" int GetFieldMonsterSize_02077a20(struct Struct_02077788_2* monster);
extern "C" int func_02039760(void* arg0);

// USA: UpdateFieldMonsterChaseState_02077788
extern "C" ARM void UpdateFieldMonsterChaseState_02077788(struct Struct_02077788* monster) {
    GameState* gameState = GameState::GetInstance();
    void* wireless = func_0202ae18();
    GameObject* member = gameState->GetPartyMemberByIndex(monster->targetObjectIndex_166_);
    if (member == 0) {
        return;
    }

    Vector3fix memberPosition = func_020341e0(member);
    Vector3fix direction;
    Vector3fix_Subtract(&memberPosition, &monster->obj3D_0_.position_, &direction);
    Vector3fix_Normalize(&direction, &direction);
    int angle = fix32_Atan2(direction.x, direction.z);
    SetFacing_02033834((struct Struct_02033834_2*)monster, angle);

    monster->maxMoveSpeed_b4_ = 0x1c2;
    monster->moveSpeed_b2_ = 0x1c2;
    SetMotionIfDifferent_02033b68((struct Struct_02033b68*)monster, 1);

    int wallTriangle = GetCollidedWallTriangle_02033f44((struct Struct_02033f44*)monster);
    int isBlockedByWall = 0;
    if (wallTriangle != 0) {
        int facing = monster->targetFacing_ae_;
        if (func_020322c0(wallTriangle, &facing, facing) < 0x199) {
            isBlockedByWall = 1;
        }
    }
    if (isBlockedByWall) {
        SetFieldMonsterState_02076ccc(monster, 1);
        monster->searchWaitTime_154_ = 0;
        if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
            SendFieldMonsterIdleState_020794f8(monster, 0, 0);
        }
        return;
    }

    unsigned short protagonistIndex = monster->targetObjectIndex_166_;
    if (member->obj3D_.unknown_0_ & 0x1000) {
        protagonistIndex = 0;
    }
    if (!IsLocalWirelessOn_0202b7d8((int*)wireless) || protagonistIndex == GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)wireless)) {
        Vector3fix chasedMemberPosition = func_020341e0(member);
        int memberRadius = member->obj3D_.GetRadius();
        int scaleX = monster->obj3D_0_.GetScale().x * 15;
        int halfSize = GetFieldMonsterSize_02077a20((struct Struct_02077788_2*)monster) >> 1;
        long long scaledHalfSize = (long long)halfSize * scaleX;
        int reach = (memberRadius >> 1) + (int)((scaledHalfSize + 0x800) >> 12);
        int distance = Vector3fix_Distance(&chasedMemberPosition, &monster->obj3D_0_.position_);
        if ((distance != 0 && reach > distance) || distance > 0x7800) {
            SetFieldMonsterState_02076ccc(monster, 1);
            monster->searchWaitTime_154_ = 0;
            monster->hasReachedOrLostTarget_17b_ = 1;
            if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
                SendFieldMonsterIdleState_020794f8(monster, 1, 0);
            }
            return;
        }
    }

    if (IsLocalWirelessOn_0202b7d8((int*)wireless) && GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)wireless) != 0) {
        return;
    }
    if (static_cast<unsigned char>(member->unk_ac[0xc0 - 0xac]) == 6 ||
        func_02039760(gameState->GetProtagonist()) == 2) {
        SetFieldMonsterState_02076ccc(monster, 1);
        monster->searchWaitTime_154_ = 0;
        if (IsLocalWirelessOn_0202b7d8((int*)wireless) && GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)wireless) == 0) {
            SendFieldMonsterIdleState_020794f8(monster, 0, 0);
        }
    }
}
