#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021d1874 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    unsigned char featureKind_4_, unknown_5_, unknown_6_, unknown_7_, unknown_8_, unknown_9_;
    unsigned char unknown_a_[2];
    unsigned int unknown_c_;
    unsigned char unknown_10_[4];
};

// USA: SendZoneFeatureOccupancy_ov017_021d1874
extern "C" ARM void SendZoneFeatureOccupancy_ov017_021d1874(int featureKind, int bmdjId, int entryId, int occupancyChange, unsigned char playerIndex, unsigned char isInstant, unsigned int arg6) {
    Struct_ov017_021d1874 packet;
    void* packetQueue = func_0202ae24();
    unsigned char* body = &packet.featureKind_4_;
    packet.kind_0_ = 0xae;
    body[0] = featureKind;
    body[1] = bmdjId;
    body[2] = entryId;
    body[3] = occupancyChange;
    body[4] = playerIndex;
    body[5] = isInstant;
    *(unsigned int*)(body + 8) = arg6;
    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
