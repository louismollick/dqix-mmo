#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct ActiveZone_020288e0 {
    unsigned short zoneId_0_;
    unsigned short unknown_2_0_ : 2;
    unsigned short isInUse_2_2_ : 1;
    unsigned short unknown_2_3_ : 13;
    char unknown_4_[0xc];
    SafeAllocator* pMonsterAllocator_10_;
#if !defined(jpn)
    SafeAllocator* pStringAllocator_14_;
#endif
    char unknown_18_[0x300];
};

struct Struct_02028a54 {
    GameObject gameObject_0_;
    char unknown_13c_[0x5c];
};

extern "C" void ResetActiveZone_020289c4(ActiveZone_020288e0*);
extern "C" void ClearGameObjectByIndex_0200fd48(GameState*, int);
extern "C" void SetGameObjectByIndex_0200fd38(GameState*, int, GameObject*);
extern "C" void func_0202ae18();
extern "C" void GetZone3D_02012fe4();
extern "C" void InitFieldMonster_02076a8c(GameObject*);

// USA: ActivateZone_02028a54
extern "C" ARM int ActivateZone_02028a54(ActiveZone_020288e0* activeZones, int zoneId)
{
    GameState* gameState = GameState::GetInstance();
    func_0202ae18();
    GetGameResources();
    GetZone3D_02012fe4();
    gameState->GetGrottoStruct();
    for (int i = 0; i < 4; ++i) {
        if (zoneId == activeZones[i].zoneId_0_) return 0;
    }
    int slotIndex = -1;
    for (int i = 0; i < 4; ++i) {
        if (!activeZones[i].isInUse_2_2_) {
            slotIndex = i;
            break;
        }
    }
    if (slotIndex < 0) return 0;
    ActiveZone_020288e0* activeZone = &activeZones[slotIndex];
    ResetActiveZone_020289c4(activeZone);
    activeZone->isInUse_2_2_ = 1;
    activeZone->zoneId_0_ = zoneId;
    activeZone->pMonsterAllocator_10_->Reset();
#if !defined(jpn)
    activeZone->pStringAllocator_14_->Reset();
#endif
    Struct_02028a54* monsters = (Struct_02028a54*)activeZone->pMonsterAllocator_10_->Allocate(0x1320);
    int monsterIndex = 0;
    if (!monsters) {
        int firstClearedObjectIndex = slotIndex * 12 + 0x70;
        for (; monsterIndex < 12; ++monsterIndex) ClearGameObjectByIndex_0200fd48(gameState, monsterIndex + firstClearedObjectIndex);
        return 0;
    }
    int firstObjectIndex = slotIndex * 12;
    firstObjectIndex += 0x70;
    for (; monsterIndex < 12; ++monsterIndex) {
        InitFieldMonster_02076a8c(&monsters[monsterIndex].gameObject_0_);
        monsters[monsterIndex].gameObject_0_.obj3D_.MakeHidden();
        SetGameObjectByIndex_0200fd38(gameState, monsterIndex + firstObjectIndex, &monsters[monsterIndex].gameObject_0_);
    }
    return 1;
}
