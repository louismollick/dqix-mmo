#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);
extern "C" void* func_0202ae18(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);

struct Struct_ov017_021ce400 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    short npcCompanionKind_4_;
    short zoneId_6_;
    unsigned char unknown_8_[12];
};

// USA: SendNPCCompanion_ov017_021ce400
extern "C" ARM void SendNPCCompanion_ov017_021ce400(int npcCompanionKind, int zoneId) {
    void* packetQueue = func_0202ae24();
    if (IsNotLocalWirelessGuest_0202c508(func_0202ae18()) != 0 && npcCompanionKind > 0) {
        Struct_ov017_021ce400 packet;
        packet.kind_0_ = 0x27;
        packet.npcCompanionKind_4_ = npcCompanionKind;
        packet.zoneId_6_ = zoneId;
        QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
    }
}
