#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021ccc34 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    unsigned char memberIndex_4_0_ : 3;
    unsigned char partIndex_4_3_ : 1;
    unsigned char unknown_4_4_ : 4;
    unsigned char skillPoints_5_[15];
};

struct Struct_ov017_021ccc34_2 {
    char unknown_0_[0x464];
    unsigned char skillPoints_464_;
};

// USA: QueuePartyMemberSkillPointsPackets_ov017_021ccc34
extern "C" ARM void QueuePartyMemberSkillPointsPackets_ov017_021ccc34(int memberIndex) {
    GameState* gameState = GameState::GetInstance();
    GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
    if (!partyMember) return;
    int memberData = func_02053c6c((unsigned char*)partyMember);
    if (!memberData) return;

    void* packetQueue = func_0202ae24();
    struct Struct_ov017_021ccc34 packet;
    unsigned char sentMemberIndex = (unsigned char)memberIndex;
    packet.kind_0_ = 0xe;
    packet.memberIndex_4_0_ = sentMemberIndex;
    packet.partIndex_4_3_ = 0;
    int i;
    for (i = 0; i < 15; i++) {
        packet.skillPoints_5_[i] = *(unsigned char*)((char*)memberData + 0x464 + i);
    }
    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);

    packet.partIndex_4_3_ = 1;
    for (i = 0; i < 12; i++) {
        struct Struct_ov017_021ccc34_2* shiftedMemberData = (struct Struct_ov017_021ccc34_2*)((char*)memberData + (i + 15));
        packet.skillPoints_5_[i] = shiftedMemberData->skillPoints_464_;
    }
    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
