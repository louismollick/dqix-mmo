#include <globaldefs.h>
#include "World/Object3D.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
enum { Enum_020771fc_24 = 0x14 };
#else
enum { Enum_020771fc_24 = 0x18 };
#endif

struct Struct_020771fc {
    char unknown_0_[4];
    short unknown_4_;
    short positionY_6_;
    short unknown_8_;
};

struct Struct_020771fc_2 {
    char unknown_0_[2];
    short monsterId_2_;
    short objectIndex_4_;
    char unknown_6_[0x3e];
    Vector3i position_44_;
    Vector3i rotation_50_;
    char unknown_5c_[0xae - 0x5c];
    short targetFacing_ae_;
    char unknown_b0_[2];
    unsigned short moveSpeed_b2_;
    unsigned short maxMoveSpeed_b4_;
    char unknown_b6_[0x139 - 0xb6];
    unsigned char speedLevel_139_;
    char unknown_13a_[0x154 - 0x13a];
    int searchWaitTime_154_;
    Vector3i targetPosition_158_;
    unsigned short targetNodeId_164_;
    char unknown_166_[0x17c - 0x166];
    unsigned char isStoppedByWall_17c_;
};

struct ActiveZone_020fdd44;
struct NodeGraph_0201a300_11;
struct Struct_02033b68;
struct Struct_02033f44;
struct Struct_02033834_2;
struct LocalWireless_0202c1a4;
struct Struct_020771fc_3 {
    unsigned short currentZoneID_0_;
#if defined(jpn)
    char unknown_2_[0x442];
#else
    char unknown1_2_[0x422];
#endif
    int isLoadPending_424_;
};

extern "C" void* func_0202ae18(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" int func_020322c0(void* arg0, int* arg1);
extern "C" void SendFieldMonsterIdleState_020794f8(Struct_020771fc_2* monster, int hasReachedOrLostTarget, int isStoppedByWall);
extern "C" Struct_020771fc_3* GetZone3D_02012fe4(void);
extern "C" int GetGroundHeight_02018fbc(Struct_020771fc_3* zone, Vector3i* position);
extern "C" void func_ov017_021c9400(int arg0, int arg1, int arg2, Vector3i arg3, Vector3i arg4, int arg5);
extern "C" int GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4* wireless);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" ActiveZone_020fdd44* GetActiveZones_02027ca4(void);
extern "C" ActiveZone_020fdd44* FindActiveZone_02028bd0(ActiveZone_020fdd44* zones, int zoneId);
extern "C" Struct_020771fc* FindNodeGraphNode_020283c0(NodeGraph_0201a300_11* graph, int nodeId);
extern "C" void SetMotionIfDifferent_02033b68(Struct_02033b68* object, int motion);
extern "C" void* GetCollidedWallTriangle_02033f44(Struct_02033f44* object);
extern "C" void SetFieldMonsterState_02076ccc(void* monster, int state);
extern "C" void SetFacing_02033834(Struct_02033834_2* object, int angle);

// USA: UpdateFieldMonsterWalkState_020771fc
extern "C" ARM void UpdateFieldMonsterWalkState_020771fc(Struct_020771fc_2* monster) {
    void* wireless = func_0202ae18();
    Vector3i horizontalPosition = monster->position_44_;
    horizontalPosition.y = 0;
    Vector3i horizontalTarget = monster->targetPosition_158_;
    horizontalTarget.y = 0;
    int distance = Vector3fix_Distance(&horizontalPosition, &horizontalTarget);
    SetMotionIfDifferent_02033b68((Struct_02033b68*)monster, 1);
    switch (monster->speedLevel_139_) {
    case 0:
        monster->maxMoveSpeed_b4_ = 0;
        monster->moveSpeed_b2_ = 0;
        break;
    case 1:
        monster->maxMoveSpeed_b4_ = 0x9a;
        monster->moveSpeed_b2_ = 0x9a;
        break;
    case 2:
        monster->maxMoveSpeed_b4_ = 0xe6;
        monster->moveSpeed_b2_ = 0xe6;
        break;
    case 3:
        monster->maxMoveSpeed_b4_ = 0x1c2;
        monster->moveSpeed_b2_ = 0x1c2;
        break;
    }
    int hasArrived = 0;
    void* wallTriangle = GetCollidedWallTriangle_02033f44((Struct_02033f44*)monster);
    int isBlockedByWall = 0;
    if (wallTriangle != 0) {
        int facing = monster->targetFacing_ae_;
        if (func_020322c0(wallTriangle, &facing) < 0x199) {
            isBlockedByWall = 1;
        }
    }
    if (isBlockedByWall != 0) {
        SetFieldMonsterState_02076ccc(monster, 1);
        monster->searchWaitTime_154_ = 0;
        monster->isStoppedByWall_17c_ = 1;
        if (IsLocalWirelessOn_0202b7d8((int*)wireless) != 0) {
            SendFieldMonsterIdleState_020794f8(monster, 0, 1);
        }
        return;
    }
    if (wallTriangle == 0) {
        Vector3i toTarget;
        Vector3fix_Subtract(&monster->targetPosition_158_, &horizontalPosition, &toTarget);
        if (Vector3fix_Length(&toTarget) < 0x1000) {
            hasArrived = 1;
            SetFieldMonsterState_02076ccc(monster, 1);
        }
        Vector3fix_Normalize(&toTarget, &toTarget);
        SetFacing_02033834((Struct_02033834_2*)monster, fix32_Atan2(toTarget.x, toTarget.z));
    }
    if (distance < 0x1000) {
        Vector3i groundPosition = monster->position_44_;
        if (IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
            ActiveZone_020fdd44* zones = GetActiveZones_02027ca4();
            int zoneId = ((Object3D*)monster)->GetField06();
            ActiveZone_020fdd44* activeZone = FindActiveZone_02028bd0(zones, zoneId);
            if (activeZone != 0) {
                NodeGraph_0201a300_11* nodeGraph = (NodeGraph_0201a300_11*)((char*)activeZone + Enum_020771fc_24);
                if (nodeGraph != 0) {
                    Struct_020771fc* targetNode = FindNodeGraphNode_020283c0(nodeGraph, monster->targetNodeId_164_);
                    if (targetNode != 0) {
                        groundPosition.y = targetNode->positionY_6_ << 0xc;
                        monster->position_44_ = groundPosition;
                    }
                }
            }
            Struct_020771fc_3* zone = GetZone3D_02012fe4();
            unsigned short currentZoneID = zone->currentZoneID_0_;
            if (currentZoneID == ((Object3D*)monster)->GetField06() && zone->isLoadPending_424_ == 0) {
                groundPosition.y = GetGroundHeight_02018fbc(zone, &groundPosition);
                monster->position_44_ = groundPosition;
            }
        }
        hasArrived = 1;
        SetFieldMonsterState_02076ccc(monster, 1);
    }
    if (hasArrived == 0) {
        return;
    }
    if (IsLocalWirelessOn_0202b7d8((int*)wireless) == 0) {
        return;
    }
    if (GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless) != 0) {
        return;
    }
    int zoneId = ((Object3D*)monster)->GetField06();
    int monsterId = monster->monsterId_2_;
    int relativeIndex = monster->objectIndex_4_ - 0x70;
    Vector3i* position = &monster->position_44_;
    Vector3i* rotation = &monster->rotation_50_;
    int slotIndex = relativeIndex % 0xc;
    if (slotIndex >= 0 && slotIndex < 0xc) {
        func_ov017_021c9400(zoneId, slotIndex, monsterId, *position, *rotation, -1);
    }
}
