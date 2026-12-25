#include <globaldefs.h>
#include "Graphics/SPRSprite.h"


extern int GetFileFromNARCInMemory(const char* filename);

extern int gMessageWindowSpritePathFormat_020ef7c4;

struct Struct_0202f310 { char unknown_0_[0x28]; };

// USA: LoadMessageWindowSprites_0202f310
extern "C" ARM void LoadMessageWindowSprites_0202f310(char* sprites, void* allocator, void* iconArchiveFile) {
    struct Struct_0202f310 path;
    char* sprite;
    int i;
    sprite = sprites;
    for (i = 0; i < 8; i++) {
        int spriteFile;
        sprintf((char*)(&path), (const char*)(&gMessageWindowSpritePathFormat_020ef7c4), i);
        spriteFile = GetFileFromNARCInMemory((const char*)&path);
        ((SPRSprite*)(sprite))->Reset();
        ((SPRSprite*)(sprite))->LoadFromSPR((const void*)(spriteFile), (SafeAllocator*)(allocator));
        sprite += 0x88;
    }
}
