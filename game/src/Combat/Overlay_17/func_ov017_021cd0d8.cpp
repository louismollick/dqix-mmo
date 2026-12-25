#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021cd0d8 {
    unsigned char packetType_0_;
    unsigned char unknown_1_[3];
    unsigned char memberIndex_4_0_ : 3;
    unsigned char count_4_3_ : 3;
    unsigned char unknown_4_6_ : 2;
    unsigned char unknown_5_;
    short skillEntryIds_6_[7];
};

// USA: QueueLearnedSkillEntriesPacket_ov017_021cd0d8
extern "C" ARM void QueueLearnedSkillEntriesPacket_ov017_021cd0d8(int memberIndex, unsigned short* learnedSkillEntryIds, int learnedSkillEntryCount) {
    void* packetQueue = func_0202ae24();
    int sentCount;
    int packetIndex;

    struct Struct_ov017_021cd0d8 packet;
    packet.packetType_0_ = 0x10;
    packet.memberIndex_4_0_ = (unsigned char)memberIndex;

    sentCount = 0;
    packetIndex = 0;
    while (sentCount < learnedSkillEntryCount) {
        int i = 0;
        for (; i < 7; i++) {
            if (learnedSkillEntryCount <= sentCount + i) {
                break;
            }
            packet.skillEntryIds_6_[i] = learnedSkillEntryIds[packetIndex * 7 + i];
        }
        packet.count_4_3_ = i;
        QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
        sentCount += packet.count_4_3_;
        packetIndex++;
    }
}
