#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" ARM void* GetBattle_ov017_021b8470(void* battleManager);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(void* battle, short* indices, int maxCount, int filterFlags);
extern "C" int CollectEnemyCombatantIndices_ov000_0215eb1c(void* battle, short* indices, int maxCount, int filterFlags);
extern "C" int GetCombatantCell_020493a4(unsigned char* combatant);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021c812c {
    unsigned char recipientIndex_0_0_ : 4;
    unsigned char isRequest_0_4_ : 1;
    unsigned char unknown_0_5_ : 3;
    unsigned char partyCells_1_[4];
    unsigned char enemyCells_5_[8];
    unsigned char unknown_d_[3];
};

struct Struct_ov017_021c812c_2 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    Struct_ov017_021c812c body_4_;
};

// USA: SendCombatantCellsOrRequest_ov017_021c812c
extern "C" ARM void SendCombatantCellsOrRequest_ov017_021c812c(unsigned char recipientIndex, int isRequest) {
#if defined(jpn)
 enum { Enum_ov017_021c812c_1816=0x508 };
#else
 enum { Enum_ov017_021c812c_1816=0x718 };
#endif
    GameState* gameState = GameState::GetInstance();
    char* gameResources = (char*)GetGameResources();
    void* packetQueue = func_0202ae24();

    Struct_ov017_021c812c_2 packet;
    memset(&packet, 0, sizeof(packet));
    packet.kind_0_ = 0x74;
    packet.body_4_.recipientIndex_0_0_ = recipientIndex;
    packet.body_4_.isRequest_0_4_ = isRequest;
    Struct_ov017_021c812c* body = &packet.body_4_;

    if (isRequest == 0) {
        for (int i = 0; i < 4; i++) {
            body->partyCells_1_[i] = 0xff;
        }
        for (int i = 0; i < 8; i++) {
            body->enemyCells_5_[i] = 0xff;
        }
        void* battle = GetBattle_ov017_021b8470(*(void**)(gameResources + 0x3000 + Enum_ov017_021c812c_1816));
        if (battle != NULL) {
            short combatantIndices[8];
            int combatantCount = CollectPartyCombatantIndices_ov000_0215e9fc(battle, combatantIndices, 8, 0x10);
            for (int i = 0; i < combatantCount; i++) {
                GameObject* partyCombatant = gameState->GetCombatantByIndex(combatantIndices[i]);
                if (partyCombatant != NULL) {
                    int partySlot = partyCombatant->obj3D_.unknown_4_;
                    body->partyCells_1_[partySlot] = GetCombatantCell_020493a4((unsigned char*)partyCombatant);
                }
            }
            combatantCount = CollectEnemyCombatantIndices_ov000_0215eb1c(battle, combatantIndices, 8, 0x10);
            for (int i = 0; i < combatantCount; i++) {
                GameObject* enemyCombatant = gameState->GetCombatantByIndex(combatantIndices[i]);
                if (enemyCombatant != NULL) {
                    int enemySlot = enemyCombatant->obj3D_.unknown_4_ - 0xc0;
                    body->enemyCells_5_[enemySlot] = GetCombatantCell_020493a4((unsigned char*)enemyCombatant);
                }
            }
        }
    }
    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
