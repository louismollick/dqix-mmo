#pragma once

#include <globaldefs.h>
#include "NitroSDK/Matrix.h"
#include "Memory/SafeAllocator.h"

struct Struct_020210f8 {
    int unknown_0_;
    char* pName_4_;
    char unknown_8_[0x1c];
};

struct Sprite_02043368_2 {
    unsigned short unknown_0_, unknown_2_;
    void* unknown_4_;
    void* unknown_8_;
    unsigned int unknown_c_, unknown_10_, unknown_14_, unknown_18_;
    unsigned short unknown_1c_, unknown_1e_, unknown_20_;
    unsigned char unknown_22_, unknown_23_, unknown_24_, unknown_25_;
    signed char unknown_26_;
    char unknown_27_;
};

struct Struct_02021578 {
    unsigned char unknown_0_[0x40];
    Sprite_02043368_2* pMetatiles_40_;
    unsigned char unknown_44_[8];
    unsigned short metatileCount_4c_;
    unsigned short unknown_4e_;
    unsigned char isSubScreen_50_;
    unsigned char unknown_51_[3];
};

struct BGLayer_02020cb8 {
    int unknown_0_;
    char unknown_4_[8];
    unsigned char unknown_c_;
    unsigned char unknown_d_;
    unsigned short palettesInUse_e_;
    int screenBlocks_10_, screenData_14_, screenSize_18_;
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char unknown_1d_, unknown_1e_, unknown_1f_;
};

struct Struct_02024518;
struct Struct_02021f88;

struct Struct_02020554 {
    char* inline_02023218() { return (char*)unknown_5b4_; }
    char* inline_02023218_2() { return (char*)&unknown_5b4_[0x40]; }
    unsigned char unknown_0_;
    unsigned char unknown_1_;
    char minimapName_2_[0x10];
    unsigned char isMinimapNameChanged_12_;
    unsigned char unknown_13_;
    int scrollMode_14_;
    int mapOffsetX_18_;
    int mapOffsetY_1c_;
    Struct_020210f8* pImages_20_;
    int imageCount_24_;
    int unknown_28_;
    Struct_02024518* pPieces_2c_;
    int pieceCount_30_;
    int unknown_34_;
    fix32_t mapScale_38_;
    fix32_t unknown_3c_;
    fix32_t unknown_40_;
    int leaderMapX_44_;
    int centerMapY_48_;
    BGLayer_02020cb8 floorMapLayer_4c_;
    void* floorMapScreen_6c_;
    int floorMapFirstTile_70_;
    int fillByte_74_;
    unsigned char unknown_78_[0x94 - 0x78];
    Struct_02021578 spriteSet_94_;
    Sprite_02043368_2 metatiles_e8_[28];
    char backgroundImageName_548_[0x10];
    unsigned char unknown_558_[4];
    unsigned char isRedrawPending_55c_;
    unsigned char panelUpdateMask_55d_;
    unsigned char unknown_55e_;
    unsigned char unknown_55f_;
    int unknown_560_[4];
    unsigned char unknown_570_[4];
    unsigned char unknown_574_[0x5a4 - 0x574];
    int flags_5a4_;
    unsigned char unknown_5a8_;
    unsigned char unknown_5a9_[3];
    fix32_t unknown_5ac_;
    fix32_t centerZOrY_5b0_;
#if defined(jpn)
    unsigned char unknown_5b4_[0x6a8 - 0x5b4];
#else
    unsigned char unknown_5b4_[0x754 - 0x5b4];
#endif
    Struct_02021f88* pZoneGroups_754_;
    unsigned char partyOrder_758_[4];
    unsigned char partyCount_75c_;
    unsigned char unknown_75d_;
    unsigned char unknown_75e_[2];
    int unknown_760_;
    unsigned char isTreasureMapInfoVisible_764_;
    unsigned char unknown_765_;
    short unknown_766_;
    unsigned char hasTreasureMapImage_768_;
    unsigned char unknown_769_[3];
    int unknown_76c_;
    int unknown_770_;
    int unknown_774_;
    unsigned char unknown_778_;
    unsigned char hasLoadedTreasureMarkers_779_;
    unsigned char unknown_77a_;
    unsigned char unknown_77b_;
    int unknown_77c_;
    unsigned char unknown_780_;
    unsigned char unknown_781_[0x9b4 - 0x781];
    int unknown_9b4_;
    unsigned char isTreasureMarkerLoadPending_9b8_;
    unsigned char treasureMarkerLoadStep_9b9_;
    unsigned char isTreasureMarkerShown_9ba_;
    unsigned char unknown_9bb_;
    int unknown_9bc_;
    unsigned char isBlinkPhase_9c0_;
    unsigned char unknown_9c1_;
    signed char step_9c2_;
    unsigned char isLoading_9c3_;
    unsigned char isSubScreenFadeInPending_9c4_;
    unsigned char isMinimapLoadPending_9c5_;
    unsigned char unknown_9c6_;
    unsigned char isMapLoadFailed_9c7_;
    unsigned char subScreenFadeInDelay_9c8_;
    unsigned char unknown_9c9_[3];
    int minimapSpriteLoadTaskId_9cc_;
    int minimapScriptLoadTaskId_9d0_;
    int backgroundImageLoadTaskId_9d4_;
    int imageLoadTaskIds_9d8_[8];
    int mapNameLoadTaskId_9f8_;
    int treasureMapBGLoadTaskId_9fc_;
    int treasureMapImageLoadTaskId_a00_;
    int treasureMapMinimapSpriteLoadTaskId_a04_;
    int unknown_a08_;
    int unknown_a0c_;
    int grottoMapSpriteLoadTaskId_a10_;
    int floorLabelLoadTaskId_a14_;
    int floorMapCharacterLoadTaskId_a18_;
    int floorMapPaletteLoadTaskId_a1c_;
    int worldMapImageLoadTaskId_a20_;
    int worldMapSpriteLoadTaskId_a24_;
    int worldMapScriptLoadTaskId_a28_;
    int unknown_a2c_;
    int shipMapPositionsLoadTaskId_a30_;
    unsigned char unknown_a34_;
    unsigned char unknown_a35_[0x10];
    unsigned char treasureMapImageName_a45_[0x10];
    unsigned char treasureMapName_a55_[0x20];
#if !defined(jpn)
    unsigned char unknown_a75_[0x20];
#endif
    unsigned char treasureMapLevel_a95_;
    unsigned char unknown_a96_;
    unsigned char unknown_a97_;
    unsigned char unknown_a98_[4];
    int unknown_a9c_;
    short unknown_aa0_;
    unsigned char unknown_aa2_[0x100];
#if !defined(jpn)
    char mapName_ba2_[0x40];
    unsigned char unknown_be2_[2];
    int mapNameWidth_be4_;
    int mapNameScrollOffset_be8_;
    short mapNameScrollState_bec_;
    short mapNameScrollWaitCount_bee_;
    unsigned char mapNameBackgroundTile_bf0_[0x40];
#endif
};

#if defined(jpn)
typedef int Type_02020aec;
#else
typedef int* Type_02020aec;
#endif

extern "C" void ResetSubScreenDisplay_02020720(Struct_02020554* subScreenDisplay);
// The caller supplies its display context; this global screen setup does not read it.
extern "C" void func_02020838(Struct_02020554* arg0);
extern "C" void LoadMinimapSprites_02020aec(Struct_02020554* subScreenDisplay, Type_02020aec loadTaskId, SafeAllocator* allocator);
extern "C" void RunMinimapScript_02020c18(Struct_02020554* subScreenDisplay, Type_02020aec loadTaskId, SafeAllocator* allocator);
