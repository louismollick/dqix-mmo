#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" int func_02053c6c(unsigned char* gameObject);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct HeldItemsBody_ov017_021cff8c {
    int memberIndex_0_;
    unsigned char startSlot_4_;
    unsigned char count_5_;
    short itemIds_6_[4];
};

struct HeldItemsPacket_ov017_021cff8c_2 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    struct HeldItemsBody_ov017_021cff8c body_4_;
};

// USA: SendPartyMemberHeldItems_ov017_021cff8c
extern "C" ARM void SendPartyMemberHeldItems_ov017_021cff8c(int memberIndex, int isForced) {
    void* packetQueue = func_0202ae24();
    GameState* gameState = GameState::GetInstance();
    unsigned char* party = (unsigned char*)GetParty_02010828(gameState);

    int isSendAllowed = 0;
    if (isForced) {
        isSendAllowed = 1;
    } else {
        int i;
        for (i = 0; i < party[0xf7c]; i++) {
            unsigned char* partyEntry = party + i;
            if (memberIndex == partyEntry[0xf78]) { isSendAllowed = 1; break; }
        }
    }
    if (!isSendAllowed) return;

    GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
    if (!partyMemberBase) return;

    int memberData = func_02053c6c((unsigned char*)partyMemberBase);
    if (!memberData) return;

    short* heldItems = (short*)(memberData + 0x454);

    struct HeldItemsPacket_ov017_021cff8c_2 packet;
    struct HeldItemsBody_ov017_021cff8c* body = &packet.body_4_;
    packet.kind_0_ = 0xa8;
    body->memberIndex_0_ = memberIndex;
    body->count_5_ = 4;
    body->startSlot_4_ = 0;
    int itemIndex;
    for (itemIndex = 0; itemIndex < body->count_5_; itemIndex++) {
        body->itemIds_6_[itemIndex] = heldItems[body->startSlot_4_ + itemIndex];
    }
    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);

    unsigned char nextStartSlot = body->count_5_;
    int nextItemIndex = 0;
    body->startSlot_4_ = nextStartSlot;
    for (; nextItemIndex < body->count_5_; nextItemIndex++) {
        body->itemIds_6_[nextItemIndex] = heldItems[body->startSlot_4_ + nextItemIndex];
    }
    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
