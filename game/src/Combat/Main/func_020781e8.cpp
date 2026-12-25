#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);

struct LocalWireless_0202c1a4;
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);

struct Struct_ov009_0218aa28 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
};

extern "C" struct Struct_ov009_0218aa28 func_02034104(GameObject* arg0);

struct Struct_02033834_2;
extern "C" void SetFacing_02033834(struct Struct_02033834_2* object, int angle);

struct Struct_ov001_021592bc {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
};
struct Vector3i;
void Vector3fixMultiplyScalar(Vector3i const*, int, Vector3i*);

struct Struct_02033b68;
extern "C" void SetMotionIfDifferent_02033b68(struct Struct_02033b68* object, int motion);

struct Struct_02039df4;

extern "C" int _s32_div_f(int arg0, int arg1);

extern "C" void SendFieldMonsterMoveState_ov017_021c927c(int zoneId, int slotIndex, int monsterId, struct Struct_ov009_0218aa28 targetPosition, int targetFacing, int state, int targetObjectIndex);

struct Struct_020781e8 {
    char unknown_0_[0x2];
    short monsterId_2_;
    short objectIndex_4_;
    char unknown_6_[0x3e];
    struct Struct_ov009_0218aa28 position_44_;
    char unknown_50_[0x62];
    short moveSpeed_b2_;
    short maxMoveSpeed_b4_;
    char unknown_b6_[0xa2];
    struct Struct_ov009_0218aa28 targetPosition_158_;
    char unknown_164_[0x2];
    unsigned short targetObjectIndex_166_;
    char unknown_168_[0x12];
    unsigned char isAlertMarkShown_17a_;
};

// USA: EnterFieldMonsterFleeAndFadeState_020781e8
extern "C" ARM int EnterFieldMonsterFleeAndFadeState_020781e8(struct Struct_020781e8* monster) {
    GameState* gameState = GameState::GetInstance();
    GameObject* member = gameState->GetPartyMemberByIndex(monster->targetObjectIndex_166_);
    if (member == NULL) {
        return 0;
    }

    int angle = 0;
    void* wireless = func_0202ae18();
    if (!IsLocalWirelessOn_0202b7d8((int*)wireless) || GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)wireless) == 0) {
        struct Struct_ov009_0218aa28 memberPosition = func_02034104(member);
        struct Struct_ov009_0218aa28 fleeDirection;
        Vector3fix_Subtract((const Vector3fix*)&memberPosition, (const Vector3fix*)&monster->position_44_, (Vector3fix*)&fleeDirection);
        Vector3fix_Normalize((const Vector3fix*)&fleeDirection, (Vector3fix*)&fleeDirection);
        fleeDirection.unknown_0_ = -fleeDirection.unknown_0_;
        fleeDirection.unknown_4_ = -fleeDirection.unknown_4_;
        fleeDirection.unknown_8_ = -fleeDirection.unknown_8_;
        angle = fix32_Atan2(fleeDirection.unknown_0_, fleeDirection.unknown_8_);
        SetFacing_02033834((struct Struct_02033834_2*)monster, angle);
        fleeDirection.unknown_4_ = 0;
        Vector3fixMultiplyScalar((Vector3i const*)&fleeDirection, 0x5000, (Vector3i*)&fleeDirection);
        Vector3fix_Add((const Vector3fix*)&monster->position_44_, (const Vector3fix*)&fleeDirection, (Vector3fix*)&monster->targetPosition_158_);
    }

    monster->maxMoveSpeed_b4_ = 0x1c2;
    monster->moveSpeed_b2_ = 0x1c2;
    SetMotionIfDifferent_02033b68((struct Struct_02033b68*)monster, 1);
    ((Object3D*)((unsigned char*)monster))->DisableFlag(0x80);
    monster->isAlertMarkShown_17a_ = 0;

    if (IsLocalWirelessOn_0202b7d8((int*)wireless) && GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)wireless) == 0) {
        int monsterZoneId = ((Object3D*)((struct Struct_02039df4*)monster))->GetField06();
        int monsterId = monster->monsterId_2_;
        struct Struct_ov009_0218aa28* targetPosition = &monster->targetPosition_158_;
        int slotIndex = (monster->objectIndex_4_ - 0x70) % 0xc;
        if (slotIndex >= 0 && slotIndex < 0xc) {
            struct Struct_ov009_0218aa28 targetPositionCopy = *targetPosition;
            SendFieldMonsterMoveState_ov017_021c927c(monsterZoneId, slotIndex, monsterId, targetPositionCopy, angle, 7, monster->targetObjectIndex_166_);
        }
    }
    return 1;
}
