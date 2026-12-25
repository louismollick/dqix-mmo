#include <globaldefs.h>

#include "Combat/ActionDisplay.h"
#include "GameState/GameState.h"
#include "NitroSDK/Memory.h"
#include "std_library_functions.h"

#if defined(jpn)
enum { Enum_02024e78_2496 = 0x914 };
#else
enum { Enum_02024e78_2496 = 0x9c0 };
#endif

struct Struct_02024e78 {
    int unknown_0_;
    int imageIndex_4_;
    int x_8_;
    int y_c_;
};

struct Struct_02024e78_2 {
    unsigned char unknown_0_[0x18];
    int mapOffsetX_18_;
    int mapOffsetY_1c_;
    unsigned char unknown_20_[0xc];
    Struct_02024e78 *pPieces_2c_;
    int pieceCount_30_;
    unsigned char unknown_34_[4];
    fix32_t mapScale_38_;
    unsigned char unknown_3c_[8];
    int leaderMapX_44_;
    int leaderMapY_48_;
    unsigned char unknown_4c_[0x510];
    unsigned char isRedrawPending_55c_;
    unsigned char unknown_55d_[0x47];
    int flags_5a4_;
    unsigned char unknown_5a8_[Enum_02024e78_2496 - 0x5a8];
    unsigned char isBlinkPhase_9c0_;
};

struct Struct_02024518_2;
struct Struct_02024518_3;
struct BGImage_02020fc4_3;
struct Struct_0202441c;
struct Struct_02024d48;

extern "C" void *GetBGVRAMManager_0203b628();
extern "C" void *GetZone3D_02012fe4();
extern "C" void FillBGScreenBuffer_0203b718(void *bgVRAMManager, int screen, int bg, int fillByte);
extern "C" Struct_02024518_3 *func_02027878(Struct_02024518_2 *arg0, int arg1);
extern "C" void DrawBGImage_0203bcb8(BGImage_02020fc4_3 *image, int x, int y);
extern "C" void UpdateMinimapBlink_0202441c(Struct_0202441c *subScreenDisplay);
extern "C" int IsMarkerMemberVisible_020243b8(void *subScreenDisplay, int memberIndex);
extern "C" int func_02024d48(Struct_020236dc* arg0, int arg1);
extern "C" void DrawMetatileAt_0202756c(void *subScreenDisplay, int positionX, int positionY, int metatileIndex, unsigned char destinationObjIndex, unsigned char priority,
                              unsigned short palette, unsigned char rotScaleDataIndex, int scaleX, int scaleY);

// USA: DrawFixedMinimap_02024e78
extern "C" ARM void DrawFixedMinimap_02024e78(void *subScreenDisplay) {
    Struct_02024e78_2 *subScreenDisplayView = static_cast<Struct_02024e78_2 *>(subScreenDisplay);
    GameObject *currentLeader             = GameState::GetInstance()->GetUnknownGameObject();
    void *bgVRAMManager            = GetBGVRAMManager_0203b628();
    GetZone3D_02012fe4();
    Vector3i leaderPosition = currentLeader->obj3D_.position_;
    Struct_020236dc markers[17];
    unsigned char groupMarkerCounts[32];
    memset(groupMarkerCounts, 0, sizeof(groupMarkerCounts));
    int markerCount     = CollectMinimapMarkers_020236dc(markers, groupMarkerCounts, &leaderPosition);
    fix32_t mapScale = subScreenDisplayView->mapScale_38_;
    int leaderMapX   = (int) ((float) FIX32_MULTIPLY(leaderPosition.x, mapScale) / 4096.0f);
    int leaderMapY   = (int) ((float) FIX32_MULTIPLY(leaderPosition.z, mapScale) / 4096.0f);
    subScreenDisplayView->leaderMapX_44_  = leaderMapX;
    subScreenDisplayView->leaderMapY_48_  = leaderMapY;

    if (subScreenDisplayView->isRedrawPending_55c_) {
        subScreenDisplayView->isRedrawPending_55c_ = 0;
        FillBGScreenBuffer_0203b718(bgVRAMManager, 1, 0, 0);
        for (int i = 0; i < subScreenDisplayView->pieceCount_30_; i++) {
            Struct_02024518_3 *minimapImage = func_02027878(static_cast<Struct_02024518_2 *>(subScreenDisplay), subScreenDisplayView->pPieces_2c_[i].imageIndex_4_);
            if (minimapImage) {
                DrawBGImage_0203bcb8(reinterpret_cast<BGImage_02020fc4_3 *>((char *) minimapImage + 8), subScreenDisplayView->pPieces_2c_[i].x_8_,
                                    subScreenDisplayView->pPieces_2c_[i].y_c_);
            }
        }
    }
    UpdateMinimapBlink_0202441c(static_cast<Struct_0202441c *>(subScreenDisplay));
    for (int i = 0; i < markerCount; i++) {
        Struct_020236dc *marker = &markers[i];
        if (!IsMarkerMemberVisible_020243b8(subScreenDisplay, marker->memberIndex_14_)) continue;
        fix32_t markerMapScale = subScreenDisplayView->mapScale_38_;
        int markerX         = (int) ((float) FIX32_MULTIPLY(marker->position_0_.x, markerMapScale) / 4096.0f) - (subScreenDisplayView->mapOffsetX_18_ << 3);
        int markerY         = (int) ((float) FIX32_MULTIPLY(marker->position_0_.z, markerMapScale) / 4096.0f) - (subScreenDisplayView->mapOffsetY_1c_ << 3);
        if (marker->indexInGroup_f_ >= 0) {
            int groupSizeIndex = groupMarkerCounts[marker->zoneGroupNumber_10_] - 1;
            markerX += gMinimapGroupMarkerOffsets_020e70f0[groupSizeIndex][marker->indexInGroup_f_][0];
            markerY += data_020e70f4[groupSizeIndex][marker->indexInGroup_f_][0];
        }
        if (subScreenDisplayView->flags_5a4_ & 1) {
            if (inline_02024518(marker->destinationObjIndex_e_)) continue;
        }
        if (!func_02024d48(marker, subScreenDisplayView->isBlinkPhase_9c0_)) continue;
        DrawMetatileAt_0202756c(subScreenDisplay, (markerX - 4) << 12, (markerY - 4) << 12, marker->metatileIndex_c_, marker->destinationObjIndex_e_, 0, marker->palette_d_,
                                 0xff, 0x1000, 0x1000);
    }
    func_02023b5c(subScreenDisplay, subScreenDisplayView->mapOffsetX_18_ << 3, subScreenDisplayView->mapOffsetY_1c_ << 3, -4, -4, 0);
    DrawMinimapBattleMarkers_02023d84(subScreenDisplay, markers, markerCount, subScreenDisplayView->mapOffsetX_18_ << 3, subScreenDisplayView->mapOffsetY_1c_ << 3, -4, -4, 0);
}

struct Struct_020251bc {
    int unknown_0_;
    int imageIndex_4_;
    int x_8_;
    int y_c_;
};

struct Struct_020251bc_2 {
    unsigned char unknown_0_[0x18];
    int mapOffsetX_18_;
    int mapOffsetY_1c_;
    unsigned char unknown_20_[0xc];
    Struct_020251bc *pPieces_2c_;
    int pieceCount_30_;
    unsigned char unknown_34_[4];
    fix32_t mapScale_38_;
    int leaderColumn_3c_;
    int leaderRow_40_;
    int leaderMapX_44_;
    int leaderMapY_48_;
    unsigned char unknown_4c_[0x74 - 0x4c];
    int fillByte_74_;
    unsigned char unknown_78_[0x55c - 0x78];
    unsigned char isRedrawPending_55c_;
    unsigned char unknown_55d_[0x5a4 - 0x55d];
    int flags_5a4_;
    unsigned char unknown_5a8_[Enum_02024e78_2496 - 0x5a8];
    unsigned char isBlinkPhase_9c0_;
};

// USA: DrawVerticallyCenteredMinimap_020251bc
extern "C" ARM void DrawVerticallyCenteredMinimap_020251bc(void *subScreenDisplay) {
    Struct_020251bc_2 *subScreenDisplayView = static_cast<Struct_020251bc_2 *>(subScreenDisplay);
    GameObject *currentLeader                  = GameState::GetInstance()->GetUnknownGameObject();
    void *bgVRAMManager                  = GetBGVRAMManager_0203b628();
    GetZone3D_02012fe4();
    Vector3fix leaderPosition = currentLeader->obj3D_.position_;
    Struct_020236dc markers[17];
    unsigned char groupMarkerCounts[32];
    memset(groupMarkerCounts, 0, sizeof(groupMarkerCounts));
    int markerCount = CollectMinimapMarkers_020236dc(markers, groupMarkerCounts, &leaderPosition);

    fix32_t mapScale  = subScreenDisplayView->mapScale_38_;
    int leaderMapX    = (int) ((float) FIX32_MULTIPLY(leaderPosition.x, mapScale) / 4096.0f);
    int leaderMapY    = (int) ((float) FIX32_MULTIPLY(leaderPosition.z, mapScale) / 4096.0f);
    subScreenDisplayView->leaderMapX_44_ = leaderMapX;
    int leaderColumn      = leaderMapX < 0 ? leaderMapX / 8 - 1 : leaderMapX / 8;
    subScreenDisplayView->leaderMapY_48_ = leaderMapY;
    int leaderRow      = leaderMapY < 0 ? leaderMapY / 8 - 1 : leaderMapY / 8;
    if (subScreenDisplayView->leaderRow_40_ != leaderRow) subScreenDisplayView->isRedrawPending_55c_ = 1;
    subScreenDisplayView->leaderColumn_3c_ = leaderColumn;
    subScreenDisplayView->leaderRow_40_ = leaderRow;

    if (subScreenDisplayView->isRedrawPending_55c_) {
        subScreenDisplayView->isRedrawPending_55c_ = 0;
        FillBGScreenBuffer_0203b718(bgVRAMManager, 1, 0, subScreenDisplayView->fillByte_74_);
        for (int i = 0; i < subScreenDisplayView->pieceCount_30_; i++) {
            Struct_02024518_3 *minimapImage =
                func_02027878(reinterpret_cast<Struct_02024518_2 *>(subScreenDisplay), subScreenDisplayView->pPieces_2c_[i].imageIndex_4_);
            if (minimapImage) {
                DrawBGImage_0203bcb8(reinterpret_cast<BGImage_02020fc4_3 *>(reinterpret_cast<unsigned char *>(minimapImage) + 8),
                                    subScreenDisplayView->pPieces_2c_[i].x_8_, subScreenDisplayView->mapOffsetY_1c_ + subScreenDisplayView->pPieces_2c_[i].y_c_ - leaderRow + 16);
            }
        }
    }
    UpdateMinimapBlink_0202441c(reinterpret_cast<Struct_0202441c *>(subScreenDisplay));
    for (int i = 0; i < markerCount; i++) {
        Struct_020236dc *marker = &markers[i];
        if (!IsMarkerMemberVisible_020243b8(subScreenDisplay, marker->memberIndex_14_)) continue;
        fix32_t markerMapScale = subScreenDisplayView->mapScale_38_;
        int markerX               = (int) ((float) FIX32_MULTIPLY(marker->position_0_.x, markerMapScale) / 4096.0f) - subScreenDisplayView->mapOffsetX_18_ * 8;
        int markerY               = (int) ((float) FIX32_MULTIPLY(marker->position_0_.z, markerMapScale) / 4096.0f) - subScreenDisplayView->leaderMapY_48_;
        if (marker->indexInGroup_f_ >= 0) {
            int groupSizeIndex = groupMarkerCounts[marker->zoneGroupNumber_10_] - 1;
            markerX += gMinimapGroupMarkerOffsets_020e70f0[groupSizeIndex][marker->indexInGroup_f_][0];
            markerY += data_020e70f4[groupSizeIndex][marker->indexInGroup_f_][0];
        }
        if (subScreenDisplayView->flags_5a4_ & 1) {
            if (inline_02024518(marker->destinationObjIndex_e_)) continue;
        }
        if (!func_02024d48(marker, subScreenDisplayView->isBlinkPhase_9c0_)) continue;
        DrawMetatileAt_0202756c(subScreenDisplay, (markerX - 4) * 0x1000, (markerY + 0x5c) * 0x1000, marker->metatileIndex_c_, marker->destinationObjIndex_e_, 0,
                                 marker->palette_d_, 0xff, 0x1000, 0x1000);
    }
    func_02023b5c(subScreenDisplay, subScreenDisplayView->mapOffsetX_18_ * 8, subScreenDisplayView->leaderMapY_48_, -4, 0x5c, 0);
    DrawMinimapBattleMarkers_02023d84(subScreenDisplay, markers, markerCount, subScreenDisplayView->mapOffsetX_18_ * 8, subScreenDisplayView->leaderMapY_48_, -4, 0x5c, 0);
}
