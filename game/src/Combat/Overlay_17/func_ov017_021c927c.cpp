#include <globaldefs.h>
#include "Combat/Overlay_1/EventArgs.h"

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

union Struct_ov017_021c927c {
    struct { unsigned char unknown_0_0_ : 4; unsigned char unknown_0_4_ : 4; } unsignedIndices_0_;
    struct { char unknown_0_0_ : 4; char unknown_0_4_ : 4; } signedIndices_0_;
};

struct Struct_ov017_021c927c_2 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    unsigned short zoneId_4_;
    unsigned char state_6_0_ : 6;
    unsigned char unknown_6_6_ : 2;
    union Struct_ov017_021c927c indices_7_;
    unsigned short targetFacing_8_;
    unsigned short targetPositionY_a_;
    int targetPositionX_c_;
    int targetPositionZ_10_;
};

// USA: SendFieldMonsterMoveState_ov017_021c927c
extern "C" ARM void SendFieldMonsterMoveState_ov017_021c927c(int zoneId, int slotIndex, int monsterId, Struct_ov001_02158efc targetPosition, int targetFacing, unsigned short state, int targetObjectIndex) {
    void* packetQueue = func_0202ae24();

    struct Struct_ov017_021c927c_2 packet;
    packet.kind_0_ = 0x88;
    packet.zoneId_4_ = (unsigned short)zoneId;
    packet.indices_7_.unsignedIndices_0_.unknown_0_0_ = (unsigned char)slotIndex;
    packet.indices_7_.signedIndices_0_.unknown_0_4_ = (char)targetObjectIndex;
    packet.state_6_0_ = state;
    packet.targetPositionX_c_ = targetPosition.x_0_;
    packet.targetPositionY_a_ = targetPosition.y_4_ >> 4;
    packet.targetPositionZ_10_ = targetPosition.z_8_;
    packet.targetFacing_8_ = (unsigned short)targetFacing;

    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
