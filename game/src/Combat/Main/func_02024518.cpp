#include <globaldefs.h>
#include "Combat/ActionDisplay.h"
#include "GameState/GameState.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "NitroSDK/Memory.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_0201b5b0 func_0201b328
#endif

#if defined(jpn)
enum { Enum_02024518_2496 = 0x914, Enum_02024518_12 = 0x4c };
#define data_020e7074 data_020e7940
#define data_020e7076 data_020e7942
#define data_020e7056 data_020e7922
#define data_020e7057 data_020e7923
#else
enum { Enum_02024518_2496 = 0x9c0, Enum_02024518_12 = 12 };
#endif

struct Struct_02024518 {
    int unknown_0_;
    int imageIndex_4_;
    int x_8_;
    int y_c_;
};

struct Struct_02024518_4 {
    unsigned char unknown_0_[0x18];
    int mapOffsetX_18_;
    int mapOffsetY_1c_;
    unsigned char unknown_20_[0xc];
    Struct_02024518 *pPieces_2c_;
    int pieceCount_30_;
    unsigned char unknown_34_[4];
    fix32_t mapScale_38_;
    unsigned char unknown_3c_[8];
    int centerMapX_44_;
    int centerMapY_48_;
    unsigned char unknown_4c_[0x6c - 0x4c];
    int floorMapScreen_6c_;
    int floorMapFirstTile_70_;
    int fillByte_74_;
    unsigned char unknown_78_[0x55c - 0x78];
    unsigned char isRedrawPending_55c_;
    unsigned char unknown_55d_[0x5a4 - 0x55d];
    int flags_5a4_;
    unsigned char unknown_5a8_[4];
    fix32_t centerX_5ac_;
    fix32_t centerZ_5b0_;
    unsigned char unknown_5b4_[Enum_02024518_2496 - 0x5b4];
    unsigned char isBlinkPhase_9c0_;
};

struct Struct_02024518_2;
struct Struct_02024518_3;
struct BGImage_02020fc4_3;
struct Struct_0202441c;
struct Struct_02024d48;

extern short data_020e7074[][2];
extern short data_020e7076[][2];
extern signed char data_020e7056[][2];
extern signed char data_020e7057[][2];

extern "C" void *GetBGVRAMManager_0203b628();
extern "C" Zone3D *GetZone3D_02012fe4();
extern "C" int func_0201b5b0(int arg0);
extern "C" void func_02027974(void *arg0, const unsigned char* arg1, int arg2);
extern "C" void func_0203b8bc(void *arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7,
                              unsigned short arg8);
extern "C" void FillBGScreenBuffer_0203b718(void *bgVRAMManager, int screen, int bg, int fillByte);
extern "C" Struct_02024518_3 *func_02027878(Struct_02024518_2 *arg0, int arg1);
extern "C" void DrawBGImage_0203bcb8(BGImage_02020fc4_3 *image, int x, int y);
extern "C" void UpdateMinimapBlink_0202441c(Struct_0202441c *subScreenDisplay);
extern "C" int IsMarkerMemberVisible_020243b8(void *subScreenDisplay, int memberIndex);
extern "C" int func_02024d48(Struct_020236dc* arg0, int arg1);
extern "C" void DrawMetatileAt_0202756c(void *subScreenDisplay, int positionX, int positionY, int metatileIndex, unsigned char destinationObjIndex, unsigned char priority,
                              unsigned short palette, unsigned char rotScaleDataIndex, int scaleX, int scaleY);

static inline ActiveGrottoClass* inline_02024518_2(Zone3D* arg0) { return &arg0->grotto_; }

// USA: DrawScrollingMinimap_02024518
// JPN: func_02023eec
extern "C" ARM void DrawScrollingMinimap_02024518(Struct_02024518_4 *subScreenDisplay) {
    int leaderZ;
    int leaderX;
    GameState *gameState  = GameState::GetInstance();
    GameObject *currentLeader    = gameState->GetUnknownGameObject();
    void *bgVRAMManager    = GetBGVRAMManager_0203b628();
    Zone3D *zone          = GetZone3D_02012fe4();
    int markerCount;
    int zoneId            = zone->currentZoneID_;
    Vector3i leaderPosition     = currentLeader->obj3D_.position_;
    Struct_020236dc markers[17];
    unsigned char groupMarkerCounts[32];
    memset(groupMarkerCounts, 0, sizeof(groupMarkerCounts));
    markerCount = CollectMinimapMarkers_020236dc(markers, groupMarkerCounts, &leaderPosition);

    fix32_t mapScale = subScreenDisplay->mapScale_38_;
    int centerMapX   = (int) ((float) FIX32_MULTIPLY(subScreenDisplay->centerX_5ac_, subScreenDisplay->mapScale_38_) / 4096.0f);
    int centerMapY   = (int) ((float) FIX32_MULTIPLY(subScreenDisplay->centerZ_5b0_, mapScale) / 4096.0f);
    int leaderMapX   = (int) ((float) FIX32_MULTIPLY(leaderPosition.x, mapScale) / 4096.0f);
    int leaderMapY   = (int) ((float) FIX32_MULTIPLY(leaderPosition.z, mapScale) / 4096.0f);
    if (leaderMapX - centerMapX > 30 || centerMapX - leaderMapX > 30) {
        if (leaderMapX > centerMapX) {
            subScreenDisplay->centerX_5ac_ += fix32_Divide((leaderMapX - centerMapX - 30) << 12, mapScale);
        } else {
            subScreenDisplay->centerX_5ac_ -= fix32_Divide((centerMapX - leaderMapX - 30) << 12, mapScale);
        }
    }
    if (leaderMapY - centerMapY > 10 || centerMapY - leaderMapY > 20) {
        if (leaderMapY > centerMapY) {
            subScreenDisplay->centerZ_5b0_ += fix32_Divide((leaderMapY - centerMapY - 10) << 12, subScreenDisplay->mapScale_38_);
        } else {
            subScreenDisplay->centerZ_5b0_ -= fix32_Divide((centerMapY - leaderMapY - 20) << 12, subScreenDisplay->mapScale_38_);
        }
    }
    mapScale         = subScreenDisplay->mapScale_38_;
    centerMapX       = (int) ((float) FIX32_MULTIPLY(subScreenDisplay->centerX_5ac_, mapScale) / 4096.0f);
    centerMapY       = (int) ((float) FIX32_MULTIPLY(subScreenDisplay->centerZ_5b0_, mapScale) / 4096.0f);
    subScreenDisplay->centerMapX_44_ = centerMapX;
    subScreenDisplay->centerMapY_48_ = centerMapY;
    int centerColumn     = centerMapX < 0 ? centerMapX / 8 - 1 : centerMapX / 8;
    int centerRow     = centerMapY < 0 ? centerMapY / 8 - 1 : centerMapY / 8;

    int aheadCellColumn;
    int aheadCellRow;
    if (func_0201b5b0(zoneId)) {
        if (subScreenDisplay->floorMapScreen_6c_ == 0) return;
        if (zone->unknown_424_ == 0) {
            unsigned char *exploredCells =
                (unsigned char*)&gameState->unk_6fc0[Enum_02024518_12] + ((zoneId % 20) - 1) * 32;
            fix32_t facingDegrees = fix32_Divide(FIX32_MULTIPLY(currentLeader->obj3D_.rotation_.y, 0xb4000), 0x3243);
            if (facingDegrees > 0xb4000) facingDegrees -= 0x168000;
            facingDegrees >>= 12;
            if (-157 > facingDegrees || facingDegrees > 157) {
                aheadCellColumn = (int) ((4.0f + (float) leaderPosition.x / 4096.0f) / 8.0f);
                aheadCellRow = (int) (((float) leaderPosition.z / 4096.0f - 2.0f) / 8.0f);
            } else {
                int isAheadCellFound = 0;
                leaderX        = leaderPosition.x;
                leaderZ        = leaderPosition.z;
                for (int i = 0; i < 7 && !isAheadCellFound; i++) {
                    if (data_020e7074[i][0] >= facingDegrees && facingDegrees > data_020e7076[i][0]) {
                        aheadCellColumn = (int) (((float) leaderX / 4096.0f + (float) data_020e7056[i][0]) / 8.0f);
                        aheadCellRow = (int) (((float) leaderZ / 4096.0f + (float) data_020e7057[i][0]) / 8.0f);
                        isAheadCellFound = 1;
                    }
                }
            }
            if (aheadCellColumn < 8) {
                exploredCells[aheadCellRow * 2] |= 1U << aheadCellColumn;
            } else {
                exploredCells[aheadCellRow * 2 + 1] |= 1U << (aheadCellColumn - 8);
            }
            int leaderCellColumn = (int) ((4.0f + (float) leaderPosition.x / 4096.0f) / 8.0f);
            int leaderCellRow = (int) ((4.0f + (float) leaderPosition.z / 4096.0f) / 8.0f);
            if (leaderCellColumn < 8) {
                exploredCells[leaderCellRow * 2] |= 1U << leaderCellColumn;
            } else {
                exploredCells[leaderCellRow * 2 + 1] |= 1U << (leaderCellColumn - 8);
            }
            ActiveGrottoClass* grotto = inline_02024518_2(zone);
            func_02027974(subScreenDisplay, grotto->floorMap_.pMapAdjacencyData, subScreenDisplay->floorMapScreen_6c_);
        }
        subScreenDisplay->isRedrawPending_55c_ = 0;
        FillBGScreenBuffer_0203b718(bgVRAMManager, 1, 0, subScreenDisplay->fillByte_74_);
        int floorMapColumn        = subScreenDisplay->mapOffsetX_18_ - centerColumn;
        int floorMapRow        = subScreenDisplay->mapOffsetY_1c_ - centerRow + 16;
        void *floorBGVRAMManager  = GetBGVRAMManager_0203b628();
        func_0203b8bc(floorBGVRAMManager, 1, 0, floorMapColumn + 32, floorMapRow, subScreenDisplay->floorMapScreen_6c_, 32, 32, subScreenDisplay->floorMapFirstTile_70_);
    } else {
        subScreenDisplay->isRedrawPending_55c_ = 0;
        FillBGScreenBuffer_0203b718(bgVRAMManager, 1, 0, subScreenDisplay->fillByte_74_);
        for (int i = 0; i < subScreenDisplay->pieceCount_30_; i++) {
            Struct_02024518_3 *minimapImage = func_02027878((Struct_02024518_2*)subScreenDisplay, subScreenDisplay->pPieces_2c_[i].imageIndex_4_);
            if (minimapImage) {
                DrawBGImage_0203bcb8((BGImage_02020fc4_3*)((char*)minimapImage + 8),
                                    subScreenDisplay->mapOffsetX_18_ + subScreenDisplay->pPieces_2c_[i].x_8_ - centerColumn + 32,
                                    subScreenDisplay->mapOffsetY_1c_ + subScreenDisplay->pPieces_2c_[i].y_c_ - centerRow + 16);
            }
        }
    }
    UpdateMinimapBlink_0202441c((Struct_0202441c*)subScreenDisplay);
    for (int i = 0; i < markerCount; i++) {
        Struct_020236dc *marker = &markers[i];
        if (!IsMarkerMemberVisible_020243b8(subScreenDisplay, marker->memberIndex_14_)) continue;
        fix32_t markerMapScale = subScreenDisplay->mapScale_38_;
        int markerX = (int) ((float) FIX32_MULTIPLY(marker->position_0_.x, markerMapScale) / 4096.0f) - subScreenDisplay->centerMapX_44_;
        int markerY = (int) ((float) FIX32_MULTIPLY(marker->position_0_.z, markerMapScale) / 4096.0f) - subScreenDisplay->centerMapY_48_;
        if (marker->indexInGroup_f_ >= 0) {
            int groupSizeIndex = groupMarkerCounts[marker->zoneGroupNumber_10_] - 1;
            markerX += gMinimapGroupMarkerOffsets_020e70f0[groupSizeIndex][marker->indexInGroup_f_][0];
            markerY += data_020e70f4[groupSizeIndex][marker->indexInGroup_f_][0];
        }
        if (subScreenDisplay->flags_5a4_ & 1) {
            if (inline_02024518(marker->destinationObjIndex_e_)) continue;
        }
        if (!func_02024d48(marker, subScreenDisplay->isBlinkPhase_9c0_)) continue;
        DrawMetatileAt_0202756c(subScreenDisplay, (markerX + 0x7c) << 12, (markerY + 0x5c) << 12, marker->metatileIndex_c_, marker->destinationObjIndex_e_, 0,
                                 marker->palette_d_, 0xff, 0x1000, 0x1000);
    }
    func_02023b5c(subScreenDisplay, subScreenDisplay->centerMapX_44_, subScreenDisplay->centerMapY_48_, 0x7c, 0x5c, 0);
    DrawMinimapBattleMarkers_02023d84(subScreenDisplay, markers, markerCount, subScreenDisplay->centerMapX_44_, subScreenDisplay->centerMapY_48_, 0x7c, 0x5c, 0);
}
