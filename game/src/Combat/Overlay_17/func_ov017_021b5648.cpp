#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Grotto/Main/ActiveGrottoClass.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
enum { Enum_ov017_021b5648_24 = 0x14, Enum_ov017_021b5648_9196 = 0x240c };
#else
enum { Enum_ov017_021b5648_24 = 0x18, Enum_ov017_021b5648_9196 = 0x23ec };
#endif

extern "C" void* func_0202ae18(void);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
struct Struct_02039df4;
extern "C" unsigned short FindNearestNodeGraphNodeIndex_02028460(void* graph, void* position);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" int SpawnFieldMonster_ov017_021a2128(void* gameResources, int zoneId, int monsterId, int encounterGroupId, void* spawnPosition, int angle, int nodeId, int monsterFlags);

struct Struct_ov017_021d6bcc { unsigned int unknown_0_, unknown_4_, z_8_; };
extern struct Struct_ov017_021d6bcc gInitialGrottoMonsterSpawnPosition_ov017_021d6bcc;

// USA: FinishZoneMonsterLoad_ov017_021b5648
extern "C" ARM void FinishZoneMonsterLoad_ov017_021b5648(char* task) {
    GameState* gameState = GameState::GetInstance();
    void* wireless = func_0202ae18();

    int i;
    for (i = 0; i < 4; i++) {
        GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
        if (partyMemberBase == 0) continue;
        void* activeZone = *(void**)(task + 0x8);
        if (*(unsigned short*)activeZone != ((Object3D*)((struct Struct_02039df4*)partyMemberBase))->GetField06()) continue;

        unsigned short nodeIndex = FindNearestNodeGraphNodeIndex_02028460((char*)activeZone + Enum_ov017_021b5648_24, (char*)partyMemberBase + 0x44);
        *(unsigned short*)((char*)partyMemberBase + 0xb8) = nodeIndex;
        ((unsigned char*)partyMemberBase)[0xc2] |= 0x40;
    }

    if (IsNotLocalWirelessGuest_0202c508(wireless) != 0 && *(unsigned short*)(task + 0x12) != 0) {
        GameState* grottoGameState = GameState::GetInstance();
        void* gameResources = GetGameResources();
        grottoGameState->GetGrottoStruct();
        ActiveGrottoClass* activeGrotto = (ActiveGrottoClass*)((char*)GetZone3D_02012fe4() + Enum_ov017_021b5648_9196);
        unsigned char environ = activeGrotto->GetActiveGrottoEnviron() & 0xff;

        struct Struct_ov017_021d6bcc spawnPosition = gInitialGrottoMonsterSpawnPosition_ov017_021d6bcc;
        switch (environ) {
            case 1: spawnPosition.z_8_ = 0xfffecccd; break;
            case 2: spawnPosition.z_8_ = 0xffff019a; break;
            case 3: spawnPosition.z_8_ = -0x13800; break;
            case 4: spawnPosition.z_8_ = 0xfffecccd; break;
            case 5: spawnPosition.z_8_ = 0xfffebb34; break;
            default: spawnPosition.z_8_ = 0xfffecccd; break;
        }

        unsigned char monsterFlags = 0;
        if (((unsigned char*)task)[0x11] == 1) monsterFlags |= 2;
        else if (((unsigned char*)task)[0x11] == 2) monsterFlags |= 4;

        SpawnFieldMonster_ov017_021a2128(gameResources, *(unsigned short*)(*(void**)(task + 0x8)),
                             *(unsigned short*)(task + 0x12), -1, &spawnPosition, 0, 0, monsterFlags);
    }

    *(unsigned short*)((char*)(*(void**)(task + 0x8)) + 2) |= 0x8;
    task[1] = 1;
}
