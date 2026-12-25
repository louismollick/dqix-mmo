#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct PartyMemberStatusBody_ov017_021c9d2c {
    unsigned char memberIndex_0_0_ : 3;
    unsigned char updatesDeathState_0_3_ : 1;
    unsigned char recalculatesStats_0_4_ : 1;
    unsigned char keptTension_1_;
    unsigned short currHP_2_;
    unsigned short maxHP_4_;
    unsigned short currMP_6_;
    unsigned short maxMP_8_;
    unsigned int statusFlags_c_;
};

struct PartyMemberStatusPacket_ov017_021c9d2c_2 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    PartyMemberStatusBody_ov017_021c9d2c body_4_;
};

static inline int inline_ov017_021c9d2c(int arg0) {
    return arg0 >= 0 && arg0 <= 3;
}

// USA: SendPartyMemberStatusValues_ov017_021c9d2c
extern "C" ARM void SendPartyMemberStatusValues_ov017_021c9d2c(int memberIndex, unsigned short currHP, unsigned short maxHP, unsigned short currMP, int maxMP, unsigned int statusFlags, unsigned char keptTension, int updateDeathState, int recalculateStats) {
    void* packetQueue = func_0202ae24();
    GameState::GetInstance();
    if (inline_ov017_021c9d2c(memberIndex)) {
        PartyMemberStatusPacket_ov017_021c9d2c_2 packet;
        packet.kind_0_ = 4;
        PartyMemberStatusBody_ov017_021c9d2c* body = &packet.body_4_;
        body->memberIndex_0_0_ = memberIndex;
        body->currHP_2_ = currHP;
        body->currMP_6_ = currMP;
        body->maxHP_4_ = maxHP;
        body->maxMP_8_ = maxMP;
        body->keptTension_1_ = keptTension;
        body->statusFlags_c_ = statusFlags;
        body->updatesDeathState_0_3_ = updateDeathState;
        body->recalculatesStats_0_4_ = recalculateStats;
        QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
    }
}
