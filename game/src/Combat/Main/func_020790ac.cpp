#include <globaldefs.h>
#include "World/Object3D.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" void __clear(void* arg0, int arg1);

extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
struct LocalWireless_0202c1a4;
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);

struct Struct_02039df4;

struct Object3D;
extern "C" int FindPartyMemberInView_02079238(Object3D* monster, int viewDistance);
extern "C" short func_020793c0(Object3D* arg0, int arg1);
extern "C" int SetFieldMonsterState_02076ccc(void* monster, int state);

struct Struct_020790ac { int unknown_0_; int unknown_4_; int unknown_8_; };
extern "C" void SendFieldMonsterState_ov017_021c95ec(int zoneId, int slotIndex, int monsterId, int state, int targetObjectIndex,
                                    struct Struct_020790ac position, int targetFacing, int hasReachedOrLostTarget, int isStoppedByWall);

struct Struct_020790ac_2 {
    char unknown_0_[2];
    short monsterId_2_;
    short objectIndex_4_;
    char unknown_6_[0x130 - 6];
    int state_130_;
    char unknown_134_[0x13a - 0x134];
    unsigned char detectionMode_13a_;
    char unknown_13b_[0x154 - 0x13b];
    unsigned int searchWaitTime_154_;
    char unknown_158_[0x166 - 0x158];
    short targetObjectIndex_166_;
    char unknown_168_[0x17b - 0x168];
    unsigned char hasReachedOrLostTarget_17b_;
};

// USA: UpdateFieldMonsterSearch_020790ac
extern "C" ARM void UpdateFieldMonsterSearch_020790ac(struct Struct_020790ac_2* monster) {
    if (monster->state_130_ != 1 && monster->state_130_ != 2) return;

    void* wireless = func_0202ae18();
    if (IsLocalWirelessOn_0202b7d8((int*)wireless) && GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)wireless) != 0) {
        return;
    }
    if (monster->searchWaitTime_154_ < 0x7d0) return;
    if (monster->hasReachedOrLostTarget_17b_ != 0) return;

    int memberIndex = -1;
    switch (monster->detectionMode_13a_) {
    case 1: memberIndex = FindPartyMemberInView_02079238((Object3D*)monster, 0x3800); break;
    case 2: memberIndex = FindPartyMemberInView_02079238((Object3D*)monster, 0x7800); break;
    case 3: memberIndex = func_020793c0((Object3D*)monster, 0x3800); break;
    case 4: memberIndex = func_020793c0((Object3D*)monster, 0x7800); break;
    default: break;
    }
    if (memberIndex == -1) return;

    monster->targetObjectIndex_166_ = memberIndex;
    SetFieldMonsterState_02076ccc(monster, 0xa);

    void* localWireless = func_0202ae18();
    if (!IsLocalWirelessOn_0202b7d8((int*)localWireless) || GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)localWireless) != 0) {
        return;
    }

    int zoneId = ((Object3D*)((struct Struct_02039df4*)monster))->GetField06();
    int monsterId = monster->monsterId_2_;
    int slotIndex = (monster->objectIndex_4_ - 0x70) % 0xc;
    if (slotIndex >= 0 && slotIndex < 0xc) {
        struct Struct_020790ac zeroPosition;
        __clear(&zeroPosition, 0xc);
        SendFieldMonsterState_ov017_021c95ec(zoneId, slotIndex, monsterId, 0xa, memberIndex, zeroPosition, 0, 0, 0);
    }
}
