#include <globaldefs.h>
#if defined(jpn)
#define IS_JPN 1
#else
#define IS_JPN 0
#endif
#include "NitroSDK/Memory.h"

struct Struct_02011930 {
    unsigned char mapType_0_;
    unsigned char qualityOrLegacyBossID_1_;
    unsigned short seedOrLegacyBossLevel_2_;
};

// USA: GetTreasureMapRequest_02011930
extern "C" ARM unsigned char GetTreasureMapRequest_02011930(void* gameState, struct Struct_02011930* mapRequest, void* discoveredBy, void* clearedBy) {
    unsigned char* gameStateBytes = (unsigned char*)gameState;
    if (gameStateBytes[(IS_JPN ? 0x61ec : 0x646c)] != 0) {
        if (mapRequest != NULL) {
            mapRequest->mapType_0_ = gameStateBytes[(IS_JPN ? 0x61f0 : 0x6470)];
            mapRequest->qualityOrLegacyBossID_1_ = gameStateBytes[(IS_JPN ? 0x61f1 : 0x6471)];
            mapRequest->seedOrLegacyBossLevel_2_ = *(unsigned short*)(gameStateBytes + (IS_JPN ? 0x61f2 : 0x6472));
        }
        if (discoveredBy != NULL) {
            VectorizedInvertedMemcpy(gameStateBytes + (IS_JPN ? 0x629f : 0x64df), discoveredBy, 0xa);
            gameStateBytes[(IS_JPN ? 0x629f : 0x64df)] = 0;
        }
        if (clearedBy != NULL) {
            VectorizedInvertedMemcpy(gameStateBytes + (IS_JPN ? 0x62a9 : 0x64e9), clearedBy, 0xa);
            gameStateBytes[(IS_JPN ? 0x62a9 : 0x64e9)] = 0;
        }
    }
    return gameStateBytes[(IS_JPN ? 0x61ec : 0x646c)];
}
