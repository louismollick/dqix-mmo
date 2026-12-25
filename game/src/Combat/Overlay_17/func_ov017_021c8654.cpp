#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);
extern "C" void func_0202ae18(void);
extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState* gameState, int index);

struct Struct_ov017_021c8654 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    int goldByMember_4_[4];
};

// USA: SendPartyGold_ov017_021c8654
extern "C" ARM void SendPartyGold_ov017_021c8654(void) {
    GameState* gameState = GameState::GetInstance();
    func_0202ae18();
    void* packetQueue = func_0202ae24();
    struct Struct_ov017_021c8654 packet;
    packet.kind_0_ = 0x77;
    int* goldByMember = packet.goldByMember_4_;
    for (int i = 0; i < 4; i++) {
        goldByMember[i] = -1;
    }

    unsigned char* party = (unsigned char*)GetParty_02010828(gameState);
    for (int i = 0; i < party[0xf7c]; i++) {
        unsigned char* partyEntry = party + i;
        unsigned char memberIndex = partyEntry[0xf78];
        GameObject* companion = GetCompanionByIndex_0200ff58(gameState, memberIndex);
        if (companion == NULL) {
            goldByMember[memberIndex] = *(int*)(party + 0xf6c);
        }
    }

    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
