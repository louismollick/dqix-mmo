#include <globaldefs.h>
#include "Combat/LootPointEvent.h"

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021d38f8 {
    unsigned char spotAction_0_;
    signed char takerObjectIndex_1_;
    unsigned char itemMask_2_;
    unsigned char spotIndex_3_;
    Struct_0208ec78 itemSpot_4_;
};

struct Struct_ov017_021d38f8_2 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    Struct_ov017_021d38f8 unknown_4_;
    unsigned char unknown_c_[8];

    Struct_ov017_021d38f8* inline_ov017_021d38f8() { return &unknown_4_; }
};

// USA: SendFieldItemSpotAction_ov017_021d38f8
extern "C" ARM void SendFieldItemSpotAction_ov017_021d38f8(unsigned char spotAction, signed char takerObjectIndex,
                                   unsigned char itemMask, unsigned char spotIndex,
                                   const Struct_0208ec78* itemSpot) {
    void* packetQueue = func_0202ae24();
    Struct_ov017_021d38f8_2 packet;
    packet.kind_0_ = 0xb7;
    Struct_ov017_021d38f8* body = packet.inline_ov017_021d38f8();
    body->spotAction_0_ = spotAction;
    body->takerObjectIndex_1_ = takerObjectIndex;
    body->itemMask_2_ = itemMask;
    body->spotIndex_3_ = spotIndex;
    body->itemSpot_4_ = *itemSpot;
    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
