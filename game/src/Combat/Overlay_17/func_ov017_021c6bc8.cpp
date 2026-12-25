#if defined(jpn)
enum { Enum_ov017_021c6bc8_1816 = 0x508 };
#else
enum { Enum_ov017_021c6bc8_1816 = 0x718 };
#endif

#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_ov017_021b8478(void* arg0);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);
extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021c6bc8 {
    unsigned short fieldMonsterId_0_;
    unsigned short memberIndex_2_;
    unsigned short currHP_4_;
    unsigned short currMP_6_;
    int statusFlags_8_;
    int timedEffectFlags_c_;
};

struct Struct_ov017_021c6bc8_2 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    struct Struct_ov017_021c6bc8 body_4_;
};

// USA: QueueBattleMemberStatusPackets_ov017_021c6bc8
extern "C" ARM void QueueBattleMemberStatusPackets_ov017_021c6bc8() {
    GameState* gameState = GameState::GetInstance();
    unsigned char* battleManager = *(unsigned char**)((char*)GetGameResources() + 0x3000 + Enum_ov017_021c6bc8_1816);
    unsigned char* battleSetup = (unsigned char*)func_ov017_021b8478(battleManager);
    void* packetQueue = func_0202ae24();

    struct Struct_ov017_021c6bc8_2 packet;
    packet.kind_0_ = 0x6e;
    struct Struct_ov017_021c6bc8* body = &packet.body_4_;

    for (int i = 0; i < 4; i++) {
        if (!IsPartyMemberInBattle_020a35e0(battleSetup, i)) {
            continue;
        }
        GameObject* combatant = gameState->GetCombatantByIndex(i);
        if (*(unsigned char*)(*(char**)((char*)combatant + 0x138) + 0x26) == 0) {
            continue;
        }
        body->fieldMonsterId_0_ = *(unsigned short*)(battleSetup + 0x8);
        body->memberIndex_2_ = (unsigned short)i;
        body->currHP_4_ = *(unsigned short*)(*(char**)((char*)combatant + 0x138) + 0x0);
        body->currMP_6_ = *(unsigned short*)(*(char**)((char*)combatant + 0x138) + 0x2);
        body->statusFlags_8_ = *(int*)(*(char**)((char*)combatant + 0x138) + 0x14);
        body->timedEffectFlags_c_ = *(int*)(*(char**)((char*)combatant + 0x138) + 0x18);
        QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
    }
}
