#if defined(jpn)
enum { Enum_02078050_1058 = 0x442 };
#else
enum { Enum_02078050_1058 = 0x422 };
#endif

#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_ov009_0218aa28 { int unknown_0_; int unknown_4_; int unknown_8_; };

extern "C" void* func_0202ae18(void* arg0);

struct Struct_02033f44;
extern "C" int* GetCollidedWallTriangle_02033f44(struct Struct_02033f44* object);

extern "C" void SetFieldMonsterState_02076ccc(void* monster, int state);

extern "C" int IsLocalWirelessOn_0202b7d8(int*);

extern "C" void SendFieldMonsterIdleState_020794f8(void* monster, int hasReachedOrLostTarget, int isStoppedByWall);

struct Struct_02033b68;
extern "C" void SetMotionIfDifferent_02033b68(struct Struct_02033b68* object, int motion);

struct Struct_02033834_2;
extern "C" void SetFacing_02033834(struct Struct_02033834_2* object, int angle);

extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);

extern "C" void* GetZone3D_02012fe4(void);

struct Struct_02039df4;

extern "C" int GetGroundHeight_02018fbc(int zone, void* position);

struct Vector3i;

struct LocalWireless_0202c1a4;
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);

struct Struct_02078050_2 {
    unsigned short currentZoneID_0_;
    unsigned char unknown_2_[Enum_02078050_1058];
    int isLoadPending_424_;
};

struct Struct_02078050 {
    char unknown_0_[0x44];
    struct Struct_ov009_0218aa28 position_44_;
    char unknown_50_[0x62];
    unsigned short moveSpeed_b2_;
    unsigned short maxMoveSpeed_b4_;
    char unknown_b6_[0x9e];
    int searchWaitTime_154_;
    struct Struct_ov009_0218aa28 targetPosition_158_;
};

// USA: UpdateFieldMonsterFleeState_02078050
extern "C" ARM void UpdateFieldMonsterFleeState_02078050(struct Struct_02078050* monster) {
    void* wireless = func_0202ae18(monster);

    if (GetCollidedWallTriangle_02033f44((struct Struct_02033f44*)monster) != 0) {
        SetFieldMonsterState_02076ccc(monster, 1);
        monster->searchWaitTime_154_ = 0;
        if (IsLocalWirelessOn_0202b7d8((int*)wireless) == 0) {
            return;
        }
        SendFieldMonsterIdleState_020794f8(monster, 0, 0);
        return;
    }

    monster->maxMoveSpeed_b4_ = 0x1c2;
    monster->moveSpeed_b2_ = 0x1c2;
    SetMotionIfDifferent_02033b68((struct Struct_02033b68*)monster, 1);

    struct Struct_ov009_0218aa28 horizontalPosition = monster->position_44_;
    horizontalPosition.unknown_4_ = 0;
    struct Struct_ov009_0218aa28 horizontalTarget = monster->targetPosition_158_;
    horizontalTarget.unknown_4_ = 0;
    struct Struct_ov009_0218aa28 direction;
    int distance;

    distance = Vector3fix_Distance((const Vector3fix*)&horizontalPosition, (const Vector3fix*)&horizontalTarget);
    Vector3fix_Subtract((const Vector3fix*)&horizontalTarget, (const Vector3fix*)&horizontalPosition, (Vector3fix*)&direction);
    Vector3fix_Normalize((const Vector3fix*)&direction, (Vector3fix*)&direction);
    SetFacing_02033834((struct Struct_02033834_2*)monster, fix32_Atan2(direction.unknown_0_, direction.unknown_8_));

    if (IsLocalWirelessGuest_0202c540(wireless) != 0) {
        return;
    }

    if (distance >= 0x1800) {
        return;
    }

    struct Struct_02078050_2* zone = (struct Struct_02078050_2*)GetZone3D_02012fe4();
    struct Struct_ov009_0218aa28 groundPosition = monster->position_44_;
    unsigned short currentZoneID = zone->currentZoneID_0_;

    if (currentZoneID == ((Object3D*)((struct Struct_02039df4*)monster))->GetField06() && zone->isLoadPending_424_ == 0) {
        groundPosition.unknown_4_ = GetGroundHeight_02018fbc((int)zone, &groundPosition);
        *(Vector3i*)((int*)&monster->position_44_) = *(Vector3i const*)((int*)&groundPosition);
    }

    SetFieldMonsterState_02076ccc(monster, 1);
    monster->searchWaitTime_154_ = 0;
    if (IsLocalWirelessOn_0202b7d8((int*)wireless) == 0) {
        return;
    }
    if (GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)wireless) != 0) {
        return;
    }
    SendFieldMonsterIdleState_020794f8(monster, 0, 0);
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
