#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24();
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021d1014 {
    unsigned char recipientIndex_0_0_ : 7;
    unsigned char isForStoredRecords_0_7_ : 1;
    unsigned char isPlayerIdRequested_1_;
};

struct Struct_ov017_021d1014_2 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    struct Struct_ov017_021d1014 body_4_;
    unsigned char unknown_6_[0x14 - 6];
};

// USA: SendBattleRecordsRequest_ov017_021d1014
extern "C" ARM void SendBattleRecordsRequest_ov017_021d1014(int recipientIndex, unsigned char isForStoredRecords, int isPlayerIdRequested) {
    void* packetQueue = func_0202ae24();
    struct Struct_ov017_021d1014_2 packet;
    struct Struct_ov017_021d1014* body = &packet.body_4_;
    body->recipientIndex_0_0_ = recipientIndex;
    packet.kind_0_ = 0x19;
    body->isForStoredRecords_0_7_ = isForStoredRecords;
    body->isPlayerIdRequested_1_ = isPlayerIdRequested;
    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
