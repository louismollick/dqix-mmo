#include <globaldefs.h>
#include "Combat/ActionDisplay.h"
#include "Combat/MapDisplay.h"
#include "GameState/GameState.h"
#include "NitroSDK/Memory.h"
#include "std_library_functions.h"

struct BGImage_02020fc4_3;
struct Struct_02024518_3;
struct Struct_02024518_2;
struct Struct_0202441c;
struct Struct_02024d48;
struct Struct_02024518 {
    int unknown_0_;
    int imageIndex_4_;
    int x_8_;
    int y_c_;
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

// USA: DrawSideViewMinimap_02025b0c
extern "C" ARM void DrawSideViewMinimap_02025b0c(Struct_02020554* subScreenDisplay) {
    GameObject* currentLeader = GameState::GetInstance()->GetUnknownGameObject();
    void* bgVRAMManager = GetBGVRAMManager_0203b628();
    GetZone3D_02012fe4();
    Vector3i leaderPosition = currentLeader->obj3D_.position_;
    Struct_020236dc markers[17];
    unsigned char groupMarkerCounts[32];
    memset(groupMarkerCounts, 0, sizeof(groupMarkerCounts));
    int markerCount = CollectMinimapMarkers_020236dc(markers, groupMarkerCounts, &leaderPosition);
    int leaderMapX;
    int centerMapY;
    fix32_t mapScale;
    mapScale = subScreenDisplay->mapScale_38_;
    leaderMapX = (int)((float)FIX32_MULTIPLY(leaderPosition.x, mapScale) / 4096.0f);
    centerMapY = (int)((float)FIX32_MULTIPLY(subScreenDisplay->centerZOrY_5b0_, mapScale) / 4096.0f);
    int leaderMapY = (int)((float)FIX32_MULTIPLY(leaderPosition.y, mapScale) / 4096.0f);
    if (centerMapY - leaderMapY > 5 || leaderMapY - centerMapY > 5) {
        if (leaderMapY < centerMapY) {
            subScreenDisplay->centerZOrY_5b0_ -= fix32_Divide((centerMapY - leaderMapY - 5) << 12, mapScale);
        } else {
            subScreenDisplay->centerZOrY_5b0_ += fix32_Divide((leaderMapY - centerMapY - 5) << 12, mapScale);
        }
    }
    centerMapY = (int)((float)FIX32_MULTIPLY(subScreenDisplay->centerZOrY_5b0_, subScreenDisplay->mapScale_38_) / 4096.0f);
    subScreenDisplay->leaderMapX_44_ = leaderMapX;
    subScreenDisplay->centerMapY_48_ = centerMapY;
    int centerRow = centerMapY < 0 ? centerMapY / 8 - 1 : centerMapY / 8;
    subScreenDisplay->isRedrawPending_55c_ = 0;
    FillBGScreenBuffer_0203b718(bgVRAMManager, 1, 0, subScreenDisplay->fillByte_74_);
    for (int i = 0; i < subScreenDisplay->pieceCount_30_; ++i) {
        Struct_02024518_3* minimapImage = func_02027878((Struct_02024518_2*)subScreenDisplay, subScreenDisplay->pPieces_2c_[i].imageIndex_4_);
        if (minimapImage) {
            int pieceRow = subScreenDisplay->mapOffsetY_1c_ + subScreenDisplay->pPieces_2c_[i].y_c_;
            int pieceColumn = subScreenDisplay->mapOffsetX_18_ + subScreenDisplay->pPieces_2c_[i].x_8_;
            DrawBGImage_0203bcb8(reinterpret_cast<BGImage_02020fc4_3*>(reinterpret_cast<unsigned char*>(minimapImage) + 8), pieceColumn + 16, centerRow + pieceRow + 16);
        }
    }
    UpdateMinimapBlink_0202441c((Struct_0202441c*)subScreenDisplay);
    for (int i = 0; i < markerCount; ++i) {
        Struct_020236dc* marker = &markers[i];
        if (!IsMarkerMemberVisible_020243b8(subScreenDisplay, marker->memberIndex_14_)) {
            continue;
        }
        fix32_t markerMapScale = subScreenDisplay->mapScale_38_;
        int markerX = (int)((float)FIX32_MULTIPLY(marker->position_0_.x, markerMapScale) / 4096.0f);
        int markerY = -((int)((float)FIX32_MULTIPLY(marker->position_0_.y, markerMapScale) / 4096.0f) - subScreenDisplay->centerMapY_48_);
        if (marker->indexInGroup_f_ >= 0) {
            int groupSizeIndex = groupMarkerCounts[marker->zoneGroupNumber_10_] - 1;
            markerX += gMinimapGroupMarkerOffsets_020e70f0[groupSizeIndex][marker->indexInGroup_f_][0];
            markerY -= data_020e70f4[groupSizeIndex][marker->indexInGroup_f_][0];
        }
        if (subScreenDisplay->flags_5a4_ & 1) {
            if (inline_02024518(marker->destinationObjIndex_e_)) {
                continue;
            }
        }
        if (!func_02024d48(marker, subScreenDisplay->isBlinkPhase_9c0_)) {
            continue;
        }
        DrawMetatileAt_0202756c(subScreenDisplay, (markerX + 0x7c) << 12, (markerY + 0x5c) << 12,
            marker->metatileIndex_c_, marker->destinationObjIndex_e_, 0, marker->palette_d_, 0xff, 0x1000, 0x1000);
    }
    func_02023b5c(subScreenDisplay, 0, subScreenDisplay->centerMapY_48_, 0x7c, 0x5c, 1);
    DrawMinimapBattleMarkers_02023d84(subScreenDisplay, markers, markerCount, 0, subScreenDisplay->centerMapY_48_, 0x7c, 0x5c, 1);
}
