#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021cd218 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    unsigned short fieldMonsterId_4_0_ : 16;
    unsigned short totalGold_6_0_ : 16;
    unsigned short turnCount_8_0_ : 16;
    unsigned short livingMemberMask_a_0_ : 4;
    unsigned short resultMonsterId_a_4_ : 12;
    unsigned short resultMessageKind_c_0_ : 4;
    unsigned short unknown_c_4_ : 12;
    unsigned char unknown_e_[6];
};

// USA: QueueBattleResultPacket_ov017_021cd218
extern "C" ARM void QueueBattleResultPacket_ov017_021cd218(unsigned short fieldMonsterId, unsigned short totalGold, unsigned short turnCount, unsigned short livingMemberMask, unsigned short resultMessageKind, unsigned short resultMonsterId) {
    void* packetQueue = func_0202ae24();

    struct Struct_ov017_021cd218 packet;
    packet.kind_0_ = 0x66;
    packet.fieldMonsterId_4_0_ = fieldMonsterId;
    packet.totalGold_6_0_ = totalGold;
    packet.turnCount_8_0_ = turnCount;
    packet.livingMemberMask_a_0_ = livingMemberMask;
    packet.resultMessageKind_c_0_ = resultMessageKind;
    packet.resultMonsterId_a_4_ = resultMonsterId;

    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
