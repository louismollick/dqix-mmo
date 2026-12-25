#include <globaldefs.h>
#include "Combat/ActionDisplay.h"
#include "GameState/GameState.h"
#include "NitroSDK/ColorEffects.h"
#include "NitroSDK/Memory.h"
#include "std_library_functions.h"
#include "Graphics/OBJSpriteSet.h"

struct BGImage_02020fc4_3;
struct Struct_02024518_3 {
    char unknown_0_[8];
    BGImage_02020fc4_3* unknown_8_;
};
struct Struct_02024518_2;
struct Struct_0202441c;
struct Struct_02024d48;
struct Struct_0202555c {
    int unknown_0_;
    int imageIndex_4_;
    int x_8_;
    int y_c_;
};
struct Struct_02000c9c_20 {
    char unknown_0_[0x28];
};
struct Struct_0202555c_2 {
    char unknown_0_[0x18];
    int mapOffsetX_18_;
    int mapOffsetY_1c_;
    char unknown_20_[0xc];
    Struct_0202555c* pPieces_2c_;
    int pieceCount_30_;
    char unknown_34_[4];
    fix32_t mapScale_38_;
    int leaderColumn_3c_;
    int centerRow_40_;
    int leaderMapX_44_;
    int centerMapY_48_;
    char unknown_4c_[0x74 - 0x4c];
    int fillByte_74_;
    char unknown_78_[0x94 - 0x78];
    int spriteSet_94_;
    char unknown_98_[0xe8 - 0x98];
    Struct_02000c9c_20 metatiles_e8_[1];
    char unknown_110_[0x55c - 0x110];
    unsigned char isRedrawPending_55c_;
    char unknown_55d_[0x5b0 - 0x55d];
    fix32_t centerZ_5b0_;
#if defined(jpn)
    char unknown_5b4_[0x914 - 0x5b4];
#else
    char unknown1_5b4_[0x9c0 - 0x5b4];
#endif
    unsigned char isBlinkPhase_9c0_;
};
extern "C" void* GetBGVRAMManager_0203b628();
extern "C" void* GetZone3D_02012fe4();
extern "C" void FillBGScreenBuffer_0203b718(void*, int, int, int);
extern "C" Struct_02024518_3* func_02027878(Struct_02024518_2*, int);
extern "C" void DrawBGImage_0203bcb8(BGImage_02020fc4_3*, int, int);
extern "C" void UpdateMinimapBlink_0202441c(Struct_0202441c*);
extern "C" int IsMarkerMemberVisible_020243b8(void*, int);
extern "C" int func_02024d48(Struct_020236dc*, int);
extern "C" void DrawMetatileAt_0202756c(void*, int, int, int, unsigned char, unsigned char, unsigned short, unsigned char, int, int);

// USA: DrawVerticallyScrollingMinimap_0202555c
extern "C" ARM void DrawVerticallyScrollingMinimap_0202555c(Struct_0202555c_2* subScreenDisplay) {
    char* metatile;
    GameObject* currentLeader;
    void* bgVRAMManager;
    int markerCount;
    int leaderMapX;
    fix32_t previousCenterZ;
    int centerMapY;
    int leaderMapY;
    int leaderAboveCenter;
    int leaderBelowCenter;
    fix32_t centerZProduct;
    int leaderColumn;
    int centerRow;
    int pieceIndex;
    Struct_02024518_3* minimapImage;
    int markerIndex;
    Struct_020236dc* marker;
    int markerX;
    int markerY;
    int groupSizeIndex;
    int isShipMarker;
    fix32_t mapScale;
    currentLeader = GameState::GetInstance()->GetUnknownGameObject();
    bgVRAMManager = GetBGVRAMManager_0203b628();
    GetZone3D_02012fe4();
    Vector3i leaderPosition = currentLeader->obj3D_.position_;
    Struct_020236dc markers[17];
    unsigned char groupMarkerCounts[32];
    memset(groupMarkerCounts, 0, sizeof(groupMarkerCounts));
    markerCount = CollectMinimapMarkers_020236dc(markers, groupMarkerCounts, &leaderPosition);
    mapScale = subScreenDisplay->mapScale_38_;
    leaderMapX = (int)((float)FIX32_MULTIPLY(leaderPosition.x, mapScale) / 4096.0f);
    previousCenterZ = subScreenDisplay->centerZ_5b0_;
    centerMapY = (int)((float)FIX32_MULTIPLY(subScreenDisplay->centerZ_5b0_, mapScale) / 4096.0f);
    leaderMapY = (int)((float)FIX32_MULTIPLY(leaderPosition.z, mapScale) / 4096.0f);
    leaderAboveCenter = centerMapY - leaderMapY;
    leaderBelowCenter = leaderMapY - centerMapY;
    if (leaderBelowCenter > 0x1e) {
        subScreenDisplay->centerZ_5b0_ += fix32_Divide((leaderBelowCenter - 0x1e) << 12, mapScale);
    } else if (leaderAboveCenter > 0x37) {
        subScreenDisplay->centerZ_5b0_ -= fix32_Divide((leaderAboveCenter - 0x37) << 12, mapScale);
    }
    centerZProduct = FIX32_MULTIPLY(previousCenterZ, subScreenDisplay->centerZ_5b0_);
    if (centerZProduct < 0) {
        subScreenDisplay->centerZ_5b0_ = 0;
    }
    mapScale = subScreenDisplay->mapScale_38_;
    centerMapY = (int)((float)FIX32_MULTIPLY(subScreenDisplay->centerZ_5b0_, mapScale) / 4096.0f);
    leaderColumn = leaderMapX < 0 ? leaderMapX / 8 - 1 : leaderMapX / 8;
    centerRow = centerMapY < 0 ? centerMapY / 8 - 1 : centerMapY / 8;
    if (subScreenDisplay->mapOffsetY_1c_ - centerRow + 14 != 0 || centerMapY % 8 != 0) {
        if (leaderBelowCenter > 0) {
            subScreenDisplay->centerZ_5b0_ = fix32_Divide((leaderMapY - 0x1e) << 12, mapScale);
        } else if (leaderAboveCenter > 0) {
            subScreenDisplay->centerZ_5b0_ = fix32_Divide((leaderMapY + 0x37) << 12, mapScale);
        }
    }
    centerMapY = (int)((float)FIX32_MULTIPLY(subScreenDisplay->centerZ_5b0_, subScreenDisplay->mapScale_38_) / 4096.0f);
    centerRow = centerMapY < 0 ? centerMapY / 8 - 1 : centerMapY / 8;
    subScreenDisplay->leaderMapX_44_ = leaderMapX;
    subScreenDisplay->centerMapY_48_ = centerMapY;
    if (subScreenDisplay->centerRow_40_ != centerRow) {
        subScreenDisplay->isRedrawPending_55c_ = 1;
    }
    subScreenDisplay->leaderColumn_3c_ = leaderColumn;
    subScreenDisplay->centerRow_40_ = centerRow;
    if (subScreenDisplay->isRedrawPending_55c_) {
        subScreenDisplay->isRedrawPending_55c_ = 0;
        FillBGScreenBuffer_0203b718(bgVRAMManager, 1, 0, subScreenDisplay->fillByte_74_);
        for (pieceIndex = 0; pieceIndex < subScreenDisplay->pieceCount_30_; ++pieceIndex) {
            minimapImage = func_02027878((Struct_02024518_2*)subScreenDisplay, subScreenDisplay->pPieces_2c_[pieceIndex].imageIndex_4_);
            if (minimapImage) {
                DrawBGImage_0203bcb8((BGImage_02020fc4_3*)((char*)minimapImage + 8), subScreenDisplay->pPieces_2c_[pieceIndex].x_8_,
                                    subScreenDisplay->mapOffsetY_1c_ + subScreenDisplay->pPieces_2c_[pieceIndex].y_c_ - centerRow + 16);
            }
        }
    }
    UpdateMinimapBlink_0202441c((Struct_0202441c*)subScreenDisplay);
    for (markerIndex = 0; markerIndex < markerCount; ++markerIndex) {
        marker = &markers[markerIndex];
        if (!IsMarkerMemberVisible_020243b8(subScreenDisplay, marker->memberIndex_14_)) {
            continue;
        }
        mapScale = subScreenDisplay->mapScale_38_;
        markerX = (int)((float)FIX32_MULTIPLY(marker->position_0_.x, mapScale) / 4096.0f) - (subScreenDisplay->mapOffsetX_18_ << 3);
        markerY = (int)((float)FIX32_MULTIPLY(marker->position_0_.z, mapScale) / 4096.0f) - subScreenDisplay->centerMapY_48_;
        if (marker->indexInGroup_f_ >= 0) {
            groupSizeIndex = groupMarkerCounts[marker->zoneGroupNumber_10_] - 1;
            markerX += gMinimapGroupMarkerOffsets_020e70f0[groupSizeIndex][marker->indexInGroup_f_][0];
            markerY += data_020e70f4[groupSizeIndex][marker->indexInGroup_f_][0];
        }
        isShipMarker = marker->destinationObjIndex_e_ == 0x74;
        if (isShipMarker) {
            DrawMetatileAt_0202756c(subScreenDisplay, (markerX - 4) << 12, (markerY + 0x5c) << 12, marker->metatileIndex_c_, marker->destinationObjIndex_e_, 0,
                                     marker->palette_d_, 0xff, 0x1000, 0x1000);
            continue;
        }
        if (!func_02024d48(marker, subScreenDisplay->isBlinkPhase_9c0_)) {
            continue;
        }
        metatile = (char*)subScreenDisplay->metatiles_e8_ + (short)marker->metatileIndex_c_ * (short)40;
        if (marker->followLineIndex_13_) {
            ColorEffect_ConfigureAlphaBlend(0x04001050, 0, 3, 8, 8);
            ((OBJSpriteSet*)((int)&subScreenDisplay->spriteSet_94_))->SetMetatileOBJMode((OBJSpriteSet::Metatile*)(metatile), 1);
        } else {
            ((OBJSpriteSet*)((int)&subScreenDisplay->spriteSet_94_))->SetMetatileOBJMode((OBJSpriteSet::Metatile*)(metatile), 0);
        }
        DrawMetatileAt_0202756c(subScreenDisplay, (markerX - 4) << 12, (markerY + 0x5c) << 12, marker->metatileIndex_c_, marker->destinationObjIndex_e_, 0,
                                 marker->palette_d_, 0xff, 0x1000, 0x1000);
    }
    func_02023b5c(subScreenDisplay, subScreenDisplay->mapOffsetX_18_ << 3, subScreenDisplay->centerMapY_48_, -4, 0x5c, 0);
    DrawMinimapBattleMarkers_02023d84(subScreenDisplay, markers, markerCount, subScreenDisplay->mapOffsetX_18_ << 3, subScreenDisplay->centerMapY_48_, -4, 0x5c, 0);
}
