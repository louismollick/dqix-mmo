#if defined(jpn)
enum { Enum_ov017_021c847c_2380 = 0x8b4 };
#else
enum { Enum_ov017_021c847c_2380 = 0x94c };
#endif

#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" void* func_0202ae24(void);
struct LocalWireless_0202c508;
extern "C" int IsNotLocalWirelessGuest_0202c508(struct LocalWireless_0202c508* wireless);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState* gameState, int index);
extern "C" int func_02053c6c(unsigned char* gameObject);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Party_ov017_021c847c {
    char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};

struct PartyTacticsPacket_ov017_021c847c_2 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    unsigned char tacticsAndPositions_4_[8];
    unsigned char unknown_c_[8];
};

// USA: SendPartyTacticsAndPositions_ov017_021c847c
extern "C" ARM void SendPartyTacticsAndPositions_ov017_021c847c(void) {
    GameState* gameState = GameState::GetInstance();
    void* wireless = func_0202ae18();
    void* packetQueue = func_0202ae24();

    struct PartyTacticsPacket_ov017_021c847c_2 packet;
    packet.kind_0_ = 0x76;
    char* tacticsAndPositions = (char*)packet.tacticsAndPositions_4_;
    int i;
    for (i = 0; i < 4; i++) {
        tacticsAndPositions[i] = -1;
        *(tacticsAndPositions + i + 4) = -1;
    }

    if (IsNotLocalWirelessGuest_0202c508((struct LocalWireless_0202c508*)wireless)) {
        int companionIndex;
        for (companionIndex = 0; companionIndex < 4; companionIndex++) {
            GameObject* companion = GetCompanionByIndex_0200ff58(gameState, companionIndex);
            if (companion != NULL) {
                int memberData = func_02053c6c((unsigned char*)companion);
                if (memberData != 0) {
                    tacticsAndPositions[companionIndex] = (unsigned char)*(int*)(memberData + Enum_ov017_021c847c_2380);
                }
            }
        }
    }

    struct Party_ov017_021c847c* party = (struct Party_ov017_021c847c*)GetParty_02010828(gameState);
    int orderIndex;
    for (orderIndex = 0; orderIndex < party->memberCount_f7c_; orderIndex++) {
        unsigned char memberIndex = party->memberObjectIndices_f78_[orderIndex];
        GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
        if (partyMemberBase != NULL) {
            int memberData = func_02053c6c((unsigned char*)partyMemberBase);
            if (memberData != 0) {
                unsigned int positionWord = *(unsigned int*)(memberData + 0x78);
                *(tacticsAndPositions + memberIndex + 4) = (unsigned char)((positionWord << 1) >> 31);
            }
        }
    }

    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
