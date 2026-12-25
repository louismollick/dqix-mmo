#include <globaldefs.h>
#include "World/ZoneLootableRecord.h"
#include "Graphics/SPRSprite.h"

struct Struct_02012fa4;

struct Struct_020966a0 {
    unsigned char unknown_0_[0x88];
};

// USA: ReleaseArrowSprites_020966a0
extern "C" ARM void ReleaseArrowSprites_020966a0(struct Struct_020966a0* arrowSprites) {
    int i;
    for (i = 0; i < 4; i++) {
        ((SPRSprite*)((struct Struct_02012fa4*)&arrowSprites[i]))->Release();
    }
}
