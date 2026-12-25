#pragma once

#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"

struct Struct_0201a300_3 {
    unsigned char id_0_;
    unsigned char areaMask_1_;
    unsigned char linkCount_2_;
    unsigned char flags_3_;
    unsigned short positionX_4_;
    unsigned short positionY_6_;
    unsigned short positionZ_8_;
    int pLinks_c_;
};

struct Struct_0201a300 { Struct_0201a300_3* pFirstNode_0_; Struct_0201a300_3* pSecondNode_4_; };
struct Struct_0201a300_2 { unsigned short unknown_0_; unsigned short unknown_2_; };

struct Struct_01ff87a4 {
    unsigned char unknown_0_;
    unsigned char unknown_1_;
    unsigned char unknown_2_;
    unsigned char unknown_3_;
    Struct_0201a300_3* unknown_4_;
    Struct_0201a300* unknown_8_;
    int unknown_c_;
    int unknown_10_;
    int unknown_14_;
    int unknown_18_;
    int unknown_1c_;
    int unknown_20_;
    unsigned char unknown_24_;
    unsigned char unknown_25_;
    unsigned char unknown_26_[2];
    Struct_0201a300_2* unknown_28_;
};

// Known prefix used by the tile graph builder and its resource-load callers.
struct Struct_0201a300_4 {
    unsigned short zoneId_0_;
    unsigned char unknown_2_[0xa];
    unsigned char hasNodeGraph_c_;
    unsigned char unknown_d_[3];
    SafeAllocator* pMonsterAllocator_10_;
#if !defined(jpn)
    int unknown_14_;
#endif
    Struct_01ff87a4 nodeGraph_18_;
};

#if defined(jpn)
#else
#endif

extern "C" int BuildGrottoNodeGraph_0201a300(Zone3D* zone, int floor, Struct_0201a300_4* activeZone,
                            const TileFeaturePlacementData* featurePlacements, FloorMap* floorMapOverride);
