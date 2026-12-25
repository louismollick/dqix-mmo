#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021cd590 {
    unsigned short fieldMonsterId_0_;
    unsigned short experienceLow_2_[4];
    unsigned char experienceHigh_a_[4];
    unsigned char unknown_e_;
    unsigned char unknown_f_;
};

// USA: QueueBattleExperiencePacket_ov017_021cd590
extern "C" ARM void QueueBattleExperiencePacket_ov017_021cd590(unsigned short fieldMonsterId, unsigned int* experienceGains, unsigned char isExperienceGiven, unsigned char arg3) {
    void* packetQueue = func_0202ae24();
    unsigned char packet[0x14];
    Struct_ov017_021cd590* body = (Struct_ov017_021cd590*)(packet + 4);
    body->unknown_e_ = isExperienceGiven;
    packet[0] = 0x6a;
    body->fieldMonsterId_0_ = fieldMonsterId;
    for (int i = 0; i < 4; i++) {
        unsigned int experienceGain = experienceGains[i];
        unsigned int experienceHigh = experienceGain & 0xff0000;
        body->experienceLow_2_[i] = experienceGain;
        experienceHigh >>= 16;
        body->experienceHigh_a_[i] = experienceHigh;
    }
    body->unknown_f_ = arg3;
    QueueOutgoingPacket_0205e330(packetQueue, packet, 0);
}
