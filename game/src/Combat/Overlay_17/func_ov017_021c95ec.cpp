#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021c95ec {
    int x_0_;
    int y_4_;
    int z_8_;
};

struct Struct_ov017_021c95ec_2 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    unsigned short zoneId_4_;
    unsigned char state_6_0_ : 6;
    unsigned char hasReachedOrLostTarget_6_6_ : 1;
    unsigned char isStoppedByWall_6_7_ : 1;
    unsigned char slotIndex_7_0_ : 4;
    signed char targetObjectIndex_7_4_ : 4;
    short targetFacing_8_;
    short positionY_a_;
    int positionX_c_;
    int positionZ_10_;
};

// USA: SendFieldMonsterState_ov017_021c95ec
extern "C" ARM void SendFieldMonsterState_ov017_021c95ec(int zoneId, int slotIndex, int monsterId, int state, int targetObjectIndex,
                                        struct Struct_ov017_021c95ec position, int targetFacing, unsigned char hasReachedOrLostTarget, unsigned char isStoppedByWall) {
    void* packetQueue = func_0202ae24();
    struct Struct_ov017_021c95ec_2 packet;
    packet.slotIndex_7_0_ = slotIndex;
    packet.targetObjectIndex_7_4_ = targetObjectIndex;
    packet.positionX_c_ = position.x_0_;
    packet.state_6_0_ = state;
    packet.hasReachedOrLostTarget_6_6_ = hasReachedOrLostTarget;
    packet.isStoppedByWall_6_7_ = isStoppedByWall;
    packet.zoneId_4_ = zoneId;
    packet.kind_0_ = 0x87;
    packet.positionY_a_ = position.y_4_ >> 4;
    packet.positionZ_10_ = position.z_8_;
    packet.targetFacing_8_ = targetFacing;
    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
