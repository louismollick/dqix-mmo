#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"

struct ActiveZone_020288e0 {
    unsigned short zoneId_0_;
    unsigned short unknown_2_0_ : 2;
    unsigned short isInUse_2_2_ : 1;
    unsigned short unknown_2_3_ : 13;
    char unknown_4_[0xc];
    SafeAllocator* pMonsterAllocator_10_;
    SafeAllocator* pStringAllocator_14_;
#if defined(jpn)
    char unknown_18_[0x2fc];
#else
    char unknown1_18_[0x300];
#endif
};

struct Struct_020288e0_2 {
#if defined(jpn)
    char unknown_0_[0x150];
#else
    char unknown1_0_[0x15c];
#endif
    int battleStartZoneId_15c_;
};

extern "C" GameObject* GetPlayerByIndex_0200fee0(GameState* gameState, int index);
extern "C" int func_02053ed0(void* arg0);
extern "C" void ClearGameObjectByIndex_0200fd48(GameState* gameState, int index);
extern "C" void ResetActiveZone_020289c4(ActiveZone_020288e0*);

// USA: ResetUnoccupiedActiveZones_020288e0
extern "C" ARM void ResetUnoccupiedActiveZones_020288e0(ActiveZone_020288e0* activeZones)
{
    GameState* gameState = GameState::GetInstance();
    for (int i = 0; i < 4; ++i) {
        ActiveZone_020288e0* activeZone = &activeZones[i];
        int zoneId = activeZones[i].zoneId_0_;
        if (!activeZone->isInUse_2_2_) continue;
        bool isOccupied = false;
        for (int j = 0; j < 4; ++j) {
            GameObject* player = GetPlayerByIndex_0200fee0(gameState, j);
            if (player == NULL) continue;
            if (!func_02053ed0(player)) {
                if (((Object3D*)player)->GetField06() != zoneId) continue;
            } else {
                if (zoneId != ((Struct_020288e0_2*)player)->battleStartZoneId_15c_) continue;
            }
            isOccupied = true;
            break;
        }
        if (isOccupied) continue;
        for (int j = 0; j < 12; ++j) {
            ClearGameObjectByIndex_0200fd48(gameState, j + (i * 12 + 0x70));
        }
        ResetActiveZone_020289c4(activeZone);
    }
}
