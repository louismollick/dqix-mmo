#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void* GetBattle_ov017_021b8470(void* battleManager);
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(void* battle, short* indices, int maxCount, int filterFlags);
extern "C" int CollectEnemyCombatantIndices_ov000_0215eb1c(void* battle, short* indices, int maxCount, int filterFlags);
extern "C" int GetCombatantCell_020493a4(unsigned char* combatant);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021c894c {
    unsigned char partyCells_0_[4];
    unsigned char enemyCells_4_[8];
    unsigned short fieldMonsterId_c_;
    unsigned char unknown_e_[2];
};

struct Struct_ov017_021c894c_2 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    struct Struct_ov017_021c894c body_4_;
};

// USA: SendCombatantCells_ov017_021c894c
extern "C" ARM void SendCombatantCells_ov017_021c894c(unsigned short fieldMonsterId) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    void* packetQueue = func_0202ae24();
    void* battle = GetBattle_ov017_021b8470(gameResources->unknown_ptr_3718);
    if (battle == NULL) {
        return;
    }

    struct Struct_ov017_021c894c_2 packet;
    short combatantIndices[8];
    memset(&packet, 0, sizeof(packet));
    struct Struct_ov017_021c894c* body = &packet.body_4_;
    packet.kind_0_ = 0x79;
    body->fieldMonsterId_c_ = fieldMonsterId;
    int partySlot;
    for (partySlot = 0; partySlot < 4; partySlot++) {
        body->partyCells_0_[partySlot] = 0xff;
    }
    int enemySlot;
    for (enemySlot = 0; enemySlot < 8; enemySlot++) {
        body->enemyCells_4_[enemySlot] = 0xff;
    }

    int combatantCount = CollectPartyCombatantIndices_ov000_0215e9fc(battle, combatantIndices, 8, 0x10);
    int partyOrderIndex;
    for (partyOrderIndex = 0; partyOrderIndex < combatantCount; partyOrderIndex++) {
        GameObject* partyCombatant = gameState->GetCombatantByIndex(combatantIndices[partyOrderIndex]);
        if (partyCombatant != NULL) {
            body->partyCells_0_[combatantIndices[partyOrderIndex]] = GetCombatantCell_020493a4((unsigned char*)partyCombatant);
        }
    }

    combatantCount = CollectEnemyCombatantIndices_ov000_0215eb1c(battle, combatantIndices, 8, 0x10);
    int enemyOrderIndex;
    for (enemyOrderIndex = 0; enemyOrderIndex < combatantCount; enemyOrderIndex++) {
        GameObject* enemyCombatant = gameState->GetCombatantByIndex(combatantIndices[enemyOrderIndex]);
        if (enemyCombatant != NULL) {
            int enemyIndex = combatantIndices[enemyOrderIndex] - 0xc0;
            body->enemyCells_4_[enemyIndex] = GetCombatantCell_020493a4((unsigned char*)enemyCombatant);
        }
    }

    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
