#include <globaldefs.h>
#include "Graphics/TextureArena.h"

extern int gTextureArenaImageSizes_ov023_021fd6ac[];
extern int gTextureArenaPaletteSizes_ov023_021fd6fc[];

// USA: InitCharacterModelTextureArenas_ov023_021e4fd8
extern "C" ARM void InitCharacterModelTextureArenas_ov023_021e4fd8(void* model) {
    char* partTextureArenas;
    int i;
    partTextureArenas = (char*)model + 0x394;
    i = 0;
    partTextureArenas = partTextureArenas + 0x400;
    for (; i < 10; i++) {
        ((TextureArena*)(partTextureArenas + i * 0x70))->Initialize(gTextureArenaImageSizes_ov023_021fd6ac[i], gTextureArenaPaletteSizes_ov023_021fd6fc[i]);
    }
}
