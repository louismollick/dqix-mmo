#include <globaldefs.h>
#include "World/ZoneLootableRecord.h"
#include "Graphics/SPRSprite.h"

struct Struct_02012fa4;

// USA: ReleaseZoneSprites_02012fa4
extern "C" ARM void ReleaseZoneSprites_02012fa4(char* sprites) {
    signed char i;
    for (i = 0; i < 4; i++) {
        ((SPRSprite*)((struct Struct_02012fa4*)(sprites + i * 0x88)))->Release();
        ((SPRSprite*)((struct Struct_02012fa4*)(sprites + i * 0x88)))->Reset();
    }
}
