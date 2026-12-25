#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021cd35c {
    unsigned short itemId_0_;
    unsigned short monsterId_2_0_ : 15;
    unsigned short unknown_3_7_ : 1;
    unsigned char dropSlot_4_;
    signed char memberIndex_5_;
};

struct Struct_ov017_021cd35c_2 {
    unsigned short fieldMonsterId_0_;
    unsigned short itemId_2_;
    unsigned short monsterId_4_;
    signed char dropRecipientMask_6_;
    unsigned char dropSlot_7_;
    signed char memberIndex_8_;
};

// USA: QueueBattleDropPackets_ov017_021cd35c
extern "C" ARM void QueueBattleDropPackets_ov017_021cd35c(unsigned short fieldMonsterId, Struct_ov017_021cd35c* drops, int dropCount, signed char dropRecipientMask) {
    void* packetQueue = func_0202ae24();
    unsigned char packet[0x14];
    packet[0] = 0x68;
    struct Struct_ov017_021cd35c_2* body = (struct Struct_ov017_021cd35c_2*)(packet + 4);
    body->fieldMonsterId_0_ = fieldMonsterId;
    if (dropCount != 0) {
        int i;
        int noRecipientMask = -1;
        for (i = 0; i < dropCount; i++, drops++) {
            body->itemId_2_ = drops->itemId_0_;
            body->monsterId_4_ = drops->monsterId_2_0_;
            body->dropSlot_7_ = drops->dropSlot_4_;
            body->memberIndex_8_ = drops->memberIndex_5_;
            if (i == dropCount - 1) body->dropRecipientMask_6_ = dropRecipientMask;
            else body->dropRecipientMask_6_ = noRecipientMask;
            QueueOutgoingPacket_0205e330(packetQueue, packet, 0);
        }
    } else {
        body->itemId_2_ = 0;
        body->monsterId_4_ = 0;
        body->dropRecipientMask_6_ = 0;
        body->memberIndex_8_ = -1;
        QueueOutgoingPacket_0205e330(packetQueue, packet, 0);
    }
}
