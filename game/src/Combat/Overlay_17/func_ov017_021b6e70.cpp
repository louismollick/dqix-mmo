#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Grotto/Main/GrottoStruct.h"
#include "Grotto/Main/TreasureMapMetadata.h"

extern "C" void* GetZone3D_02012fe4(void);
extern "C" int func_0201b5d8(int arg0);

struct BattleRequest_ov017_021b6e70 {
    unsigned char unknown_0_[0xc];
    unsigned char isRegularMapBoss_c_;
    unsigned char isLegacyMapBoss_d_;
};

// USA: SetTreasureMapBossFlags_ov017_021b6e70
extern "C" ARM bool SetTreasureMapBossFlags_ov017_021b6e70(struct BattleRequest_ov017_021b6e70* request, int monsterIndex) {
    GameState* gameState = GameState::GetInstance();
    GameObject* monster = gameState->GetMaybeFieldMonsterByIndex(monsterIndex);
    if (monster) {
        unsigned char monsterFlags = *((unsigned char*)monster + 0x17d);
        if (monsterFlags & 0x2) {
            request->isRegularMapBoss_c_ = 1;
        } else if (monsterFlags & 0x4) {
            request->isLegacyMapBoss_d_ = 1;
        }
    }

    void* zone = GetZone3D_02012fe4();
    struct GrottoStruct* grotto = gameState->GetGrottoStruct();
#if defined(jpn)
    int mapType = grotto->activeMapData.GetMapType();
#else
    int mapType = grotto->activeMapData.GetMapType();
#endif
    int zoneId = *(unsigned short*)zone;

    if (func_0201b5d8(zoneId)) {
        if (mapType == 1) {
            request->isRegularMapBoss_c_ = 1;
        } else if (mapType == 2) {
            request->isLegacyMapBoss_d_ = 1;
        }
    }

    return request->isRegularMapBoss_c_ != 0 || request->isLegacyMapBoss_d_ != 0;
}
