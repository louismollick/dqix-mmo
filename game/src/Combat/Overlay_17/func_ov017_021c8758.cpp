#include <globaldefs.h>
#include "GameState/GameState.h"
#include "NitroSDK/Matrix.h"
#include "std_library_functions.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void* GetBattle_ov017_021b8470(void* battleManager);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(void* battle, short* indices, int maxCount, int filterFlags);
extern "C" int CollectEnemyCombatantIndices_ov000_0215eb1c(void* battle, short* indices, int maxCount, int filterFlags);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021c8758 {
    Vector3i cellPosition_0_;
    short combatantIndex_c_;
    unsigned short fieldMonsterId_e_;
};

struct Struct_ov017_021c8758_2 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    struct Struct_ov017_021c8758 body_4_;
};

// USA: SendCombatantCellPositions_ov017_021c8758
extern "C" ARM void SendCombatantCellPositions_ov017_021c8758(unsigned short fieldMonsterId) {
#if defined(jpn)
 enum { Enum_ov017_021c8758_1816=0x508 };
#else
 enum { Enum_ov017_021c8758_1816=0x718 };
#endif
    GameState* gameState = GameState::GetInstance();
    unsigned char* gameResources = (unsigned char*)GetGameResources();
    void* packetQueue = func_0202ae24();
    void* battle = GetBattle_ov017_021b8470(*(void**)(gameResources + 0x3000 + Enum_ov017_021c8758_1816));
    if (battle == NULL) {
        return;
    }

    short combatantIndices[8];
    struct Struct_ov017_021c8758_2 partyPacket;
    struct Struct_ov017_021c8758_2 enemyPacket;

    int combatantCount = CollectPartyCombatantIndices_ov000_0215e9fc(battle, combatantIndices, 8, 0x10);
    for (int i = 0; i < combatantCount; i++) {
        GameObject* partyCombatant = gameState->GetCombatantByIndex(combatantIndices[i]);
        unsigned char* partyBattleState;
        if (partyCombatant == NULL || (partyBattleState = *(unsigned char**)((unsigned char*)partyCombatant + 0x13c)) == NULL) {
            continue;
        }
        memset(&partyPacket, 0, sizeof(partyPacket));
        partyPacket.kind_0_ = 0x78;
        struct Struct_ov017_021c8758* partyBody = &partyPacket.body_4_;
        partyBody->fieldMonsterId_e_ = fieldMonsterId;
        partyBody->combatantIndex_c_ = combatantIndices[i];
        partyBody->cellPosition_0_ = *(Vector3i*)(partyBattleState + 0x10);
        QueueOutgoingPacket_0205e330(packetQueue, &partyPacket, 0);
    }

    combatantCount = CollectEnemyCombatantIndices_ov000_0215eb1c(battle, combatantIndices, 8, 0x10);
    for (int i = 0; i < combatantCount; i++) {
        GameObject* enemyCombatant = gameState->GetCombatantByIndex(combatantIndices[i]);
        unsigned char* enemyBattleState;
        if (enemyCombatant == NULL || (enemyBattleState = *(unsigned char**)((unsigned char*)enemyCombatant + 0x13c)) == NULL) {
            continue;
        }
        memset(&enemyPacket, 0, sizeof(enemyPacket));
        enemyPacket.kind_0_ = 0x78;
        struct Struct_ov017_021c8758* enemyBody = &enemyPacket.body_4_;
        enemyBody->fieldMonsterId_e_ = fieldMonsterId;
        enemyBody->combatantIndex_c_ = combatantIndices[i];
        enemyBody->cellPosition_0_ = *(Vector3i*)(enemyBattleState + 0x10);
        QueueOutgoingPacket_0205e330(packetQueue, &enemyPacket, 0);
    }
}
