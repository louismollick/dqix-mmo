#include <globaldefs.h>

#include "Combat/ActionDisplay.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

struct GlobalFlags_02012de8;
extern "C" void *func_020d6c00();
extern "C" int func_02046708(GlobalFlags_02012de8 *arg0, unsigned int arg1);
extern "C" void DrawMetatileAt_0202756c(void *subScreenDisplay, int positionX, int positionY, int metatileIndex, unsigned char destinationObjIndex, unsigned char priority,
                              unsigned short palette, unsigned char rotScaleDataIndex, int scaleX, int scaleY);

struct Struct_020e7064 {
    int battleIds_0_[4];
};

extern const Struct_020e7064 data_020e7064;

struct Struct_02023d84 {
    unsigned char unknown_0_[0x38];
    fix32_t mapScale_38_;
#if defined(jpn)
    unsigned char unknown_3c_[0x914 - 0x3c];
#else
    unsigned char unknown1_3c_[0x9c0 - 0x3c];
#endif
    unsigned char isBlinkPhase_9c0_;
};

struct Struct_02023d84_2 {
#if defined(jpn)
    unsigned char unknown_0_[0x1a6];
#else
    unsigned char unknown1_0_[0x1b2];
#endif
    unsigned short battleId_1b2_;
};

// USA: DrawMinimapBattleMarkers_02023d84
extern "C" ARM void DrawMinimapBattleMarkers_02023d84(void *subScreenDisplay, Struct_020236dc *markers, int markerCount, int originMapX, int originMapY, int screenX,
                                  int screenY, int isSideView) {
    Struct_02023d84 *subScreenDisplayView = static_cast<Struct_02023d84 *>(subScreenDisplay);
    if (!subScreenDisplayView->isBlinkPhase_9c0_) return;
    Struct_020e7064 drawnBattleIds = data_020e7064;
    unsigned char drawnBattleCount   = 0;
    GameState *gameState                 = GameState::GetInstance();
    GameObject *protagonist         = gameState->GetProtagonist();
    if (!protagonist) return;
    GlobalFlags_02012de8 *globalFlags = static_cast<GlobalFlags_02012de8 *>(func_020d6c00());
    for (int i = 0; i < 4; i++) {
        GameObject *partyMember = gameState->GetPartyMemberByIndex(i);
        if (!partyMember) continue;
        unsigned short battleId = reinterpret_cast<Struct_02023d84_2 *>(partyMember)->battleId_1b2_;
        if (!battleId) continue;
        if (func_02046708(globalFlags, 0x80000)) continue;
        if (protagonist->obj3D_.GetField06() != partyMember->obj3D_.GetField06()) continue;
        bool isBattleUndrawn = true;
        for (int j = 0; j < drawnBattleCount; j++) {
            if (battleId == drawnBattleIds.battleIds_0_[j]) isBattleUndrawn = false;
        }
        if (!isBattleUndrawn) continue;
        drawnBattleIds.battleIds_0_[drawnBattleCount] = battleId;
        drawnBattleCount++;
        Struct_020236dc *marker = markers;
        for (int k = 0; k < markerCount; k++, marker++) {
            if (i != marker->memberIndex_14_) continue;
            fix32_t mapScale = subScreenDisplayView->mapScale_38_;
            int markerX         = static_cast<int>(static_cast<float>(FIX32_MULTIPLY(marker->position_0_.x, mapScale)) / 4096.0f) - originMapX;
            int markerY         = static_cast<int>(static_cast<float>(FIX32_MULTIPLY(marker->position_0_.z, mapScale)) / 4096.0f) - originMapY;
            if (isSideView) {
                markerY = -(static_cast<int>(static_cast<float>(FIX32_MULTIPLY(marker->position_0_.y, mapScale)) / 4096.0f) - originMapY);
            }
            DrawMetatileAt_0202756c(subScreenDisplay, (markerX + screenX - 1) << 12, (markerY + screenY - 1) << 12, 8,
                                     static_cast<unsigned char>(i + 0x54), 0, 0xff, 0xff, 0x1000, 0x1000);
        }
    }
}
