#include <globaldefs.h>
#include "NitroSDK/Memory.h"

struct Struct_02011818 {
    unsigned char mapType_0_;
    unsigned char qualityOrLegacyBossID_1_;
    unsigned char legacyBossLevel_2_;
    char unknown_3_;
    unsigned short seedOrMinTurns_4_;
    unsigned char unknown_6_;
    signed char discoveredBy_7_;
    char unknown_8_[0xb];
    signed char clearedBy_13_;
    char unknown_14_[0xc];
    unsigned int location_20_;
    unsigned char treasureDiscoveryFlags_24_;
    char unknown_25_;
    unsigned short legacyMinTurns_26_;
};

#if defined(jpn)
enum { Enum_02011818_0 = 0x280, Enum_02011818_0_2 = 0x240 };
#else
enum { Enum_02011818_0 = 0, Enum_02011818_0_2 = 0 };
#endif

// USA: SetTreasureMapRequest_02011818
extern "C" ARM void SetTreasureMapRequest_02011818(void* gameState, struct Struct_02011818* mapRequest) {
    unsigned char* gameStateBytes = (unsigned char*)gameState;
    gameStateBytes[0x646c - Enum_02011818_0] = 1;
    gameStateBytes[0x646d - Enum_02011818_0] = mapRequest->unknown_6_;
    gameStateBytes[0x6470 - Enum_02011818_0] = mapRequest->mapType_0_;
    if (mapRequest->mapType_0_ == 1) {
        gameStateBytes[0x6471 - Enum_02011818_0] = mapRequest->qualityOrLegacyBossID_1_;
        *(unsigned short*)(gameStateBytes + (0x6472 - Enum_02011818_0)) = mapRequest->seedOrMinTurns_4_;
    } else {
        gameStateBytes[0x6471 - Enum_02011818_0] = mapRequest->qualityOrLegacyBossID_1_;
        *(unsigned short*)(gameStateBytes + (0x6472 - Enum_02011818_0)) = mapRequest->legacyBossLevel_2_;
        if (mapRequest->legacyMinTurns_26_ != 0) *(unsigned short*)(gameStateBytes + (0x647e - Enum_02011818_0)) = mapRequest->legacyMinTurns_26_;
    }
    if (mapRequest->discoveredBy_7_ != 0) {
        VectorizedInvertedMemcpy(&mapRequest->discoveredBy_7_, gameStateBytes + (0x64df - Enum_02011818_0_2), 0xa);
    } else {
        gameStateBytes[0x64df - Enum_02011818_0_2] = 0;
    }
    if (mapRequest->clearedBy_13_ != 0) {
        VectorizedInvertedMemcpy(&mapRequest->clearedBy_13_, gameStateBytes + (0x64e9 - Enum_02011818_0_2), 0xa);
    } else {
        gameStateBytes[0x64e9 - Enum_02011818_0_2] = 0;
    }
    if (mapRequest->treasureDiscoveryFlags_24_ != 0) gameStateBytes[0x647c - Enum_02011818_0] = mapRequest->treasureDiscoveryFlags_24_;
    *(unsigned int*)(gameStateBytes + (0x6478 - Enum_02011818_0)) = mapRequest->location_20_;
    *(int*)(gameStateBytes + (0x6474 - Enum_02011818_0)) = -1;
}
