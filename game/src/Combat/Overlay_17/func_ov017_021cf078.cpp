#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
enum { Enum_ov017_021cf078_2128 = 0x7b8 };
#else
enum { Enum_ov017_021cf078_2128 = 0x850 };
#endif

extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021cf078 {
    unsigned int unknown_0_0_ : 10;
    unsigned int unknown_1_2_ : 10;
    unsigned int unknown_2_4_ : 10;
    unsigned int unknown_3_6_ : 2;
};

struct Struct_ov017_021cf078_2 {
    Struct_ov017_021cf078 bonuses_0_[3];
};

struct Struct_ov017_021cf078_3 {
    unsigned int vocation_0_0_ : 8;
    unsigned int memberIndex_1_0_ : 3;
    unsigned int recalculateStats_1_3_ : 1;
    unsigned int unknown_1_4_ : 20;
};

struct Struct_ov017_021cf078_4 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    struct {
        Struct_ov017_021cf078 unknown_0_[3];
        Struct_ov017_021cf078_3 unknown_c_;
    } body_4_;
};

// USA: QueuePartyMemberSeedBonusesPacket_ov017_021cf078
extern "C" ARM void QueuePartyMemberSeedBonusesPacket_ov017_021cf078(int memberIndex, unsigned short vocation, unsigned char recalculateStats) {
    void* packetQueue = func_0202ae24();
    GameState* gameState = GameState::GetInstance();
    GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
    if (!partyMember) return;

    int memberData = func_02053c6c((unsigned char*)partyMember);
    if (!memberData) return;

    Struct_ov017_021cf078_2* seedBonuses = (Struct_ov017_021cf078_2*)((char*)memberData + Enum_ov017_021cf078_2128);
    Struct_ov017_021cf078_2* vocationSeedBonuses = &seedBonuses[vocation];

    Struct_ov017_021cf078_4 packet;
    packet.kind_0_ = 0x15;
    Struct_ov017_021cf078* bonuses = packet.body_4_.unknown_0_;
    bonuses[0].unknown_0_0_ = vocationSeedBonuses->bonuses_0_[0].unknown_0_0_;
    bonuses[0].unknown_1_2_ = vocationSeedBonuses->bonuses_0_[0].unknown_1_2_;
    bonuses[0].unknown_2_4_ = vocationSeedBonuses->bonuses_0_[0].unknown_2_4_;
    bonuses[1].unknown_0_0_ = vocationSeedBonuses->bonuses_0_[1].unknown_0_0_;
    bonuses[1].unknown_1_2_ = vocationSeedBonuses->bonuses_0_[1].unknown_1_2_;
    bonuses[1].unknown_2_4_ = vocationSeedBonuses->bonuses_0_[1].unknown_2_4_;
    bonuses[2].unknown_0_0_ = vocationSeedBonuses->bonuses_0_[2].unknown_0_0_;
    bonuses[2].unknown_1_2_ = vocationSeedBonuses->bonuses_0_[2].unknown_1_2_;
    bonuses[2].unknown_2_4_ = vocationSeedBonuses->bonuses_0_[2].unknown_2_4_;
    Struct_ov017_021cf078_3* packetTail = (Struct_ov017_021cf078_3*)(bonuses + 3);
    packetTail->vocation_0_0_ = vocation;
    packetTail->memberIndex_1_0_ = memberIndex;
    packetTail->recalculateStats_1_3_ = recalculateStats;

    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
