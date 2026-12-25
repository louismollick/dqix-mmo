#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void* GetZone3D_02012fe4(void);
struct ActiveZone_020fdd44;
extern "C" struct ActiveZone_020fdd44* GetActiveZones_02027ca4(void);
extern "C" struct ActiveZone_020fdd44* FindActiveZone_02028bd0(struct ActiveZone_020fdd44* zones, int zoneId);

struct ActiveZone_020fdd44 {
    unsigned short zoneId_0_;
    unsigned short unknown_2_0_ : 2;
};

struct Struct_ov017_021d446c {
    unsigned short zoneId_0_;
    unsigned char unknown_2_;
    unsigned char monsterSlot_3_0_ : 4;
};

struct Struct_ov017_021d446c_2 {
    int objectIndex_0_;
    ActiveZone_020fdd44* pActiveZone_4_;
    GameObject* pFieldMonster_8_;
};

// USA: FindPacketFieldMonster_ov017_021d446c
extern "C" ARM int FindPacketFieldMonster_ov017_021d446c(Struct_ov017_021d446c* monsterReference, Struct_ov017_021d446c_2* foundMonster, int state) {
    GameState* gameState = GameState::GetInstance();
    void* zone = GetZone3D_02012fe4();
    struct ActiveZone_020fdd44* activeZones = GetActiveZones_02027ca4();

    if (monsterReference->zoneId_0_ != *(unsigned short*)zone && state != 1) {
        return 0;
    }

    struct ActiveZone_020fdd44* activeZone = FindActiveZone_02028bd0(activeZones, monsterReference->zoneId_0_);
    foundMonster->pActiveZone_4_ = activeZone;
    if (activeZone == 0) return 0;

    int objectIndex = 112 + activeZone->unknown_2_0_ * 12 + monsterReference->monsterSlot_3_0_;
    foundMonster->objectIndex_0_ = objectIndex;
    GameObject* fieldMonster = gameState->GetMaybeFieldMonsterByIndex(objectIndex);
    foundMonster->pFieldMonster_8_ = fieldMonster;
    if (fieldMonster == 0) return 0;

    int currentState = *(int*)((char*)fieldMonster + 0x130);
    if (currentState == 8) return 0;
    if (currentState == 9) return 0;
    return 1;
}
