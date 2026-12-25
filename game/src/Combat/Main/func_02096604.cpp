#include <globaldefs.h>
#include "World/ZoneLootableRecord.h"
#include "std_library_functions.h"
#include "Graphics/SPRSprite.h"

struct Struct_02012fa4;

extern char gArrowSpriteFileNameFormat_020f14d0[];

// USA: LoadArrowSprites_02096604
extern "C" ARM void LoadArrowSprites_02096604(char* arrowSprites, int allocator) {
    int i;
    char fileName[0x40];
    for (i = 0; i < 4; i++) {
        sprintf(fileName, gArrowSpriteFileNameFormat_020f14d0, i);
        ((SPRSprite*)((struct Struct_02012fa4*)(arrowSprites + i * 0x88)))->Reset();
        ((SPRSprite*)((struct Struct_02012fa4*)(arrowSprites + i * 0x88)))->LoadAnimationFromFile((const char*)(fileName), (SafeAllocator*)(allocator));
    }
    *(unsigned char*)(arrowSprites + 0x220) = 0;
    *(unsigned char*)(arrowSprites + 0x221) = 0;
    *(unsigned char*)(arrowSprites + 0x222) = 0;
    *(unsigned char*)(arrowSprites + 0x223) = 0;
    *(unsigned char*)(arrowSprites + 0x224) = 0;
    *(unsigned char*)(arrowSprites + 0x225) = 0;
    *(unsigned short*)(arrowSprites + 0x228) = 0;
    *(unsigned short*)(arrowSprites + 0x22a) = 0;
    *(unsigned short*)(arrowSprites + 0x22c) = 0;
    *(unsigned char*)(arrowSprites + 0x230) = 0;
    *(unsigned char*)(arrowSprites + 0x226) = 0;
}
