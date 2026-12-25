#include <globaldefs.h>
#include "Combat/FieldActorState.h"
#include "NitroSDK/Matrix.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
enum { Enum_02076fdc_24 = 0x14 };
#else
enum { Enum_02076fdc_24 = 0x18 };
#endif

struct ActiveZone_020fdd44;
struct NodeGraph_0201a300_11;
struct Struct_02033834_2;
struct Struct_02033b68;
struct LocalWireless_0202c1a4;

struct Struct_02076fdc {
    unsigned char id_0_;
    char unknown_1_[3];
    short positionX_4_;
    short positionY_6_;
    short positionZ_8_;
};

extern "C" struct ActiveZone_020fdd44* GetActiveZones_02027ca4();
extern "C" struct ActiveZone_020fdd44* FindActiveZone_02028bd0(struct ActiveZone_020fdd44* zones, int zoneId);
extern "C" struct Struct_02076fdc* FindNodeGraphNode_020283c0(struct NodeGraph_0201a300_11* graph, int nodeId);

extern "C" int fix32_Atan2(int arg0, int arg1);
extern "C" void SetFacing_02033834(struct Struct_02033834_2* object, int angle);
extern "C" void SetMotionIfDifferent_02033b68(struct Struct_02033b68* object, int motion);
extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);
extern "C" int _s32_div_f(int arg0, int arg1);
extern "C" void func_ov017_021c9168(int arg0, int arg1, int arg2, int arg3,
        Vector3fix arg4, Vector3fix arg5, int arg6);

// USA: EnterFieldMonsterWalkState_02076fdc
extern "C" ARM int EnterFieldMonsterWalkState_02076fdc(FieldMonster_02076a8c* monster) {
    struct ActiveZone_020fdd44* zones = GetActiveZones_02027ca4();
    struct ActiveZone_020fdd44* activeZone =
        FindActiveZone_02028bd0(zones, monster->base_0_.gameObject_0_.obj3D_0_.GetField06());
    if (activeZone == 0) {
        return 0;
    }
    struct NodeGraph_0201a300_11* nodeGraph = (struct NodeGraph_0201a300_11*)((char*)activeZone + Enum_02076fdc_24);
    if (nodeGraph == 0) {
        return 0;
    }
    struct Struct_02076fdc* targetNode = FindNodeGraphNode_020283c0(nodeGraph, monster->targetNodeId_164_);
    if (targetNode == 0) {
        return 0;
    }
    monster->targetPosition_158_.x = targetNode->positionX_4_ << 0xc;
    monster->targetPosition_158_.y = targetNode->positionY_6_ << 0xc;
    monster->targetPosition_158_.z = targetNode->positionZ_8_ << 0xc;
    Vector3fix toTarget;
    Vector3fix_Subtract(&monster->targetPosition_158_, &monster->base_0_.gameObject_0_.obj3D_0_.position_, &toTarget);
    if (Vector3fix_Length(&toTarget) < 0x1000) {
        return 0;
    }
    Vector3fix_Normalize(&toTarget, &toTarget);
    SetFacing_02033834((struct Struct_02033834_2*)monster, fix32_Atan2(toTarget.x, toTarget.z));
    monster->monsterFlags_17d_ |= 0x40;
    switch (monster->base_0_.speedLevel_139_) {
    case 0:
        monster->base_0_.gameObject_0_.maxMoveSpeed_b4_ = 0;
        monster->base_0_.gameObject_0_.moveSpeed_b2_ = 0;
        break;
    case 1:
        monster->base_0_.gameObject_0_.maxMoveSpeed_b4_ = 0x9a;
        monster->base_0_.gameObject_0_.moveSpeed_b2_ = 0x9a;
        break;
    case 2:
        monster->base_0_.gameObject_0_.maxMoveSpeed_b4_ = 0xe6;
        monster->base_0_.gameObject_0_.moveSpeed_b2_ = 0xe6;
        break;
    case 3:
        monster->base_0_.gameObject_0_.maxMoveSpeed_b4_ = 0x1c2;
        monster->base_0_.gameObject_0_.moveSpeed_b2_ = 0x1c2;
        break;
    }
    SetMotionIfDifferent_02033b68((struct Struct_02033b68*)monster, 1);
    if (monster->base_0_.previousState_134_ == 4 || monster->base_0_.previousState_134_ == 5 || monster->base_0_.previousState_134_ == 6) {
        monster->base_0_.gameObject_0_.obj3D_0_.DisableFlag(0x80);
    } else {
        monster->base_0_.gameObject_0_.obj3D_0_.EnableFlag(0x80);
    }
    void* wireless = func_0202ae18();
    if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
        if (GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)wireless) == 0) {
            int zoneId = monster->base_0_.gameObject_0_.obj3D_0_.GetField06();
            int relativeIndex = monster->base_0_.gameObject_0_.obj3D_0_.unknown_4_;
            relativeIndex -= 0x70;
            int monsterId = monster->base_0_.gameObject_0_.obj3D_0_.unknown_2_;
            Vector3fix position = monster->base_0_.gameObject_0_.obj3D_0_.position_;
            Vector3fix rotation = monster->base_0_.gameObject_0_.obj3D_0_.rotation_;
            int slotIndex = relativeIndex % 0xc;
            if (slotIndex >= 0 && slotIndex < 0xc) {
                func_ov017_021c9168(zoneId, slotIndex, monsterId, targetNode->id_0_, position, rotation, -1);
            }
        }
    }
    return 1;
}
