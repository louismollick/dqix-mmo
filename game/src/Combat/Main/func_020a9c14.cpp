#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Grotto/Main/GrottoStruct.h"
#include "Grotto/Main/TreasureMapDataStructs.h"
#include "std_library_functions.h"

struct Struct_0201165c {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
    unsigned char unknown_c_;
    char unknown_d_[3];
    unsigned char unknown_10_;
};
extern "C" void func_0201165c(char*, const void*, int, Struct_0201165c);
extern "C" void func_020a3720();
extern "C" void func_020a395c();
struct Struct_020a9c14 {
    unsigned char unknown_0_;
    unsigned char unknown_1_;
    TreasureMapMetadata maps_2_[99];
};
struct Struct_020a9c14_2 {
#if defined(jpn)
    unsigned char unknown_0_[0x6000];
#else
    unsigned char unknown1_0_[0x6400];
#endif
    Struct_020a9c14 treasureMaps_6400_;
};
struct Struct_020a9c14_3 {
#if defined(jpn)
    unsigned char unknown_0_[0x2b4];
#else
    unsigned char unknown1_0_[0xf4];
#endif
    Struct_020a9c14_2 unknown_f4_;
};
struct Struct_020a9c14_4 { int unknown_0_; int unknown_4_; int unknown_8_; };
typedef void (*Type_020a9c14)(char*, const void*, int, Struct_020a9c14_4, unsigned int, unsigned int);

// USA: RestoreTreasureMaps_020a9c14
extern "C" ARM int RestoreTreasureMaps_020a9c14(const void* savedTreasureMaps) {
    GameState* gameState = GameState::GetInstance();
    Struct_020a9c14* treasureMaps = &((Struct_020a9c14_3*)gameState)->unknown_f4_.treasureMaps_6400_;
    memcpy(treasureMaps, savedTreasureMaps, 0xad6);
    TreasureMapMetadata* treasureMap = treasureMaps->maps_2_;
    int i = 0;
    while (i < 99) {
        if (treasureMap->GetInitialByteUnknownBit()) break;
        if (i == 98) return 1;
        i++;
        treasureMap++;
    }
    func_020a3720();
    DetailedTreasureMapData mapDetails;
    ExportDetailedTreasureMapData(treasureMap, &mapDetails, false, 0);
    func_020a395c();
    if (mapDetails.mapType_ == 1) {
        reinterpret_cast<Type_020a9c14>(func_0201165c)((char*)gameState, treasureMap, mapDetails.entranceZoneID_, *reinterpret_cast<Struct_020a9c14_4*>(&mapDetails.entranceX_), mapDetails.regular_.environ_, mapDetails.regular_.startingMonsterRank_);
    } else if (mapDetails.mapType_ == 2) {
        reinterpret_cast<Type_020a9c14>(func_0201165c)((char*)gameState, treasureMap, mapDetails.entranceZoneID_, *reinterpret_cast<Struct_020a9c14_4*>(&mapDetails.entranceX_), 0, 0);
    }
    GrottoStruct* grotto = gameState->GetGrottoStruct();
    strcpy(grotto->activeMapImageName, mapDetails.mapImageName_);
    if (mapDetails.mapType_ == 1) {
        sprintf(grotto->activeMapNameNoLevel, mapDetails.regular_.nameNoLevel_);
        grotto->activeMapLevel = mapDetails.regular_.level_;
    } else if (mapDetails.mapType_ == 2) {
        sprintf(grotto->activeMapNameNoLevel, mapDetails.legacy_.mapNameNoLevel_);
        grotto->activeMapLevel = mapDetails.legacy_.level_;
    }
    return 1;
}
