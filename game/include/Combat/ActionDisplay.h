#pragma once

#include "NitroSDK/Matrix.h"
#include "NitroSDK/Memory.h"
#include <globaldefs.h>

struct Struct_020236dc {
    Vector3i position_0_;
    unsigned char metatileIndex_c_;
    unsigned char palette_d_;
    unsigned char destinationObjIndex_e_;
    signed char indexInGroup_f_;
    unsigned char zoneGroupNumber_10_;
    unsigned char isInBattle_11_;
    unsigned char isInProtagonistZone_12_;
    unsigned char followLineIndex_13_;
    unsigned char memberIndex_14_;
    unsigned char unknown_15_[3];

    inline Struct_020236dc() {
        VectorizedMemset(this, 0, sizeof(Struct_020236dc));
        indexInGroup_f_     = -1;
        memberIndex_14_ = 0xff;
    }
};

static inline int inline_02024518(unsigned char arg0) {
    return arg0 >= 0x74;
}

extern int gMinimapGroupMarkerOffsets_020e70f0[][4][2];
extern int data_020e70f4[][4][2];

extern "C" {
int CollectMinimapMarkers_020236dc(Struct_020236dc *markers, unsigned char *groupMarkerCounts, Vector3i *leaderPosition);
void func_02023b5c(void *arg0, int arg1, int arg2, int arg3, int arg4, unsigned char arg5);
void DrawMinimapBattleMarkers_02023d84(void *subScreenDisplay, Struct_020236dc *markers, int markerCount, int originMapX, int originMapY, int screenX, int screenY,
                   int isSideView);
void DrawFixedMinimap_02024e78(void *subScreenDisplay);
void DrawVerticallyCenteredMinimap_020251bc(void *subScreenDisplay);
}
